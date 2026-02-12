#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
G1机器人控制Pipeline验证器

此脚本验证从MoveIt2到控制器到G1机器人的完整控制流程。
验证包括:
1. MoveIt2接收关节位置目标并生成轨迹
2. 控制器接收轨迹并执行
3. 机器人执行轨迹并反馈关节状态
4. 使用PyBullet进行可视化验证

作者: GitHub Copilot
日期: 2025-10-20
"""

import os
import sys
import time
import json
import signal
import numpy as np
import argparse
from threading import Thread, Event, Lock
from datetime import datetime
import subprocess

# ROS2库
import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor
from rclpy.qos import QoSProfile, QoSReliabilityPolicy, QoSDurabilityPolicy, QoSHistoryPolicy

# 消息类型
from std_msgs.msg import Header
from sensor_msgs.msg import JointState
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from geometry_msgs.msg import Pose, PoseStamped, Point, Quaternion
from moveit_msgs.msg import DisplayTrajectory, RobotTrajectory, MotionPlanRequest, Constraints, PlanningOptions
from moveit_msgs.msg import JointConstraint, PositionConstraint, OrientationConstraint, RobotState
from moveit_msgs.action import MoveGroup
from control_msgs.action import FollowJointTrajectory

# PyBullet可视化
try:
    import pybullet as p
    import pybullet_data
    PYBULLET_AVAILABLE = True
except ImportError:
    PYBULLET_AVAILABLE = False
    print("WARNING: PyBullet未安装，将禁用可视化功能")

class G1PipelineValidator(Node):
    def __init__(self):
        """初始化pipeline验证器节点"""
        super().__init__('g1_pipeline_validator')
        
        self.log_dir = os.path.dirname(os.path.abspath(__file__))
        self.log_file = open(f"{self.log_dir}/pipeline_validation.log", "w")
        
        self.callback_group = ReentrantCallbackGroup()
        
        self.arm_joint_names = [
            "left_shoulder_pitch_joint", "left_shoulder_roll_joint", "left_shoulder_yaw_joint",
            "left_elbow_joint", "left_wrist_roll_joint", "left_wrist_pitch_joint", "left_wrist_yaw_joint",
            "right_shoulder_pitch_joint", "right_shoulder_roll_joint", "right_shoulder_yaw_joint",
            "right_elbow_joint", "right_wrist_roll_joint", "right_wrist_pitch_joint", "right_wrist_yaw_joint"
        ]
        
        # 先初始化所有状态变量（在启动线程之前！）
        self.current_joint_state = {}
        self.last_received_trajectory = None
        self.last_sent_goal = None
        self.planning_succeeded = False
        self.execution_succeeded = False
        self.pipeline_status = {
            "moveit_planning": False,
            "controller_execution": False,
            "joint_state_feedback": False
        }
        self.data_flow = []
        self.test_results = {}
        
        self.robot_id = None
        self.physics_client = None
        
        # 然后设置接口和可视化（可能会启动后台线程）
        self.setup_moveit_interfaces()
        self.setup_state_monitoring()
        
        if PYBULLET_AVAILABLE:
            self.setup_pybullet_visualization()
        
        self.get_logger().info("G1 Pipeline验证器已启动")
        self.get_logger().info("等待3秒以确保系统稳定...")
        time.sleep(3.0)

    def setup_moveit_interfaces(self):
        """设置MoveIt2接口"""
        self.get_logger().info("设置MoveIt2接口...")
        self.move_group_client = ActionClient(
            self, 
            MoveGroup, 
            '/move_action',  # 正确的 MoveIt2 action 名称
            callback_group=self.callback_group
        )
        
        self.trajectory_sub = self.create_subscription(
            DisplayTrajectory,
            '/display_planned_path',
            self.moveit_trajectory_callback,
            10,
            callback_group=self.callback_group
        )
        self.get_logger().info("MoveIt2接口设置完成")

    def setup_state_monitoring(self):
        """设置状态监控"""
        self.get_logger().info("设置状态监控...")
        self.joint_state_sub = self.create_subscription(
            JointState,
            '/joint_states',
            self.joint_state_callback,
            10,
            callback_group=self.callback_group
        )
        self.get_logger().info("状态监控设置完成")

    def setup_pybullet_visualization(self):
        """设置PyBullet可视化"""
        self.get_logger().info("设置PyBullet可视化...")
        
        try:
            self.physics_client = p.connect(p.GUI)
            p.setAdditionalSearchPath(pybullet_data.getDataPath())
            p.setGravity(0, 0, -9.8)
            # 禁用实时仿真，改用手动stepSimulation控制
            # p.setRealTimeSimulation(1)
            self.plane_id = p.loadURDF("plane.urdf")
            
            p.resetDebugVisualizerCamera(
                cameraDistance=2.0,
                cameraYaw=45,
                cameraPitch=-20,
                cameraTargetPosition=[0, 0, 1]
            )
            
            urdf_path = self.find_urdf_path()
            if urdf_path:
                self.robot_id = p.loadURDF(
                    urdf_path,
                    basePosition=[0, 0, 0.85],
                    baseOrientation=p.getQuaternionFromEuler([0, 0, 0]),
                    useFixedBase=True
                )
                
                self.joint_indices = {}
                num_joints = p.getNumJoints(self.robot_id)
                
                for i in range(num_joints):
                    joint_info = p.getJointInfo(self.robot_id, i)
                    joint_name = joint_info[1].decode('utf-8')
                    self.joint_indices[joint_name] = i
                
                # 打印关键关节的索引映射
                arm_joints = [j for j in self.joint_indices.keys() if 'shoulder' in j or 'elbow' in j or 'wrist' in j]
                self.get_logger().info(f"PyBullet加载了{num_joints}个关节，其中手臂关节: {arm_joints[:5]}...")
                
                self.pybullet_thread = Thread(target=self.pybullet_update_loop)
                self.pybullet_thread.daemon = True
                self.pybullet_thread.start()
                self.get_logger().info("PyBullet更新线程已启动")
            else:
                self.get_logger().warning("URDF文件不存在")
                self.robot_id = None
                
        except Exception as e:
            self.get_logger().error(f"PyBullet初始化失败: {e}")
            self.physics_client = None
            self.robot_id = None

    def find_urdf_path(self):
        """查找G1机器人的URDF文件"""
        # 检查常见位置
        potential_paths = [
            os.path.join(os.environ.get('HOME', ''), 'g1ws/unitree_ros2/g1arm/src/g1_description/urdf/g1_body29_hand14.urdf'),
            os.path.join(os.environ.get('HOME', ''), 'g1ws/unitree_ros2/g1arm/install/g1_description/share/g1_description/urdf/g1_body29_hand14.urdf'),
        ]
        
        for path in potential_paths:
            if os.path.exists(path):
                self.get_logger().info(f"找到URDF文件: {path}")
                return path
        return None

    def pybullet_update_loop(self):
        """PyBullet状态更新线程"""
        # 注意：physics_client可能是0（有效的PyBullet client ID），所以不能用not检查
        if self.physics_client is None or self.robot_id is None:
            self.get_logger().error("PyBullet更新线程无法启动: physics_client或robot_id为None")
            return
        
        self.get_logger().info(f"🔄 PyBullet更新线程开始运行 (robot_id={self.robot_id})")
        update_count = 0
        last_log_time = time.time()
        first_update = True
            
        try:
            while rclpy.ok():
                # 等待第一次接收到关节状态
                if len(self.current_joint_state) == 0:
                    time.sleep(0.1)
                    continue
                
                # 第一次更新时打印joint映射信息
                if first_update:
                    self.get_logger().info(f"📊 开始更新PyBullet，当前有{len(self.current_joint_state)}个关节状态")
                    self.get_logger().info(f"📋 PyBullet关节索引数: {len(self.joint_indices)}")
                    # 打印手臂关节映射
                    arm_joints = [j for j in self.current_joint_state.keys() if 'shoulder' in j or 'elbow' in j or 'wrist' in j]
                    self.get_logger().info(f"🦾 手臂关节: {arm_joints}")
                    first_update = False
                
                # 更新所有关节状态
                updated_joints = 0
                for joint_name, position in self.current_joint_state.items():
                    if joint_name in self.joint_indices:
                        joint_index = self.joint_indices[joint_name]
                        # 使用resetJointState立即设置位置（用于kinematic控制）
                        p.resetJointState(self.robot_id, joint_index, position, physicsClientId=self.physics_client)
                        updated_joints += 1
                
                # 强制PyBullet更新可视化
                p.stepSimulation(physicsClientId=self.physics_client)
                
                update_count += 1
                # 每3秒打印一次更新统计
                current_time = time.time()
                if current_time - last_log_time > 3.0:
                    self.get_logger().info(f"🔄 PyBullet已更新{update_count}次, 每次更新{updated_joints}个关节, ROS状态有{len(self.current_joint_state)}个关节")
                    last_log_time = current_time
                
                time.sleep(0.02)  # 50Hz更新频率
        except Exception as e:
            self.get_logger().error(f"❌ PyBullet更新线程异常: {e}")
            import traceback
            self.get_logger().error(traceback.format_exc())

    def joint_state_callback(self, msg):
        """处理关节状态更新"""
        if not self.pipeline_status["joint_state_feedback"]:
            self.pipeline_status["joint_state_feedback"] = True
            self.get_logger().info("✓ 接收到关节状态反馈")
            
        for i, name in enumerate(msg.name):
            if i < len(msg.position):
                self.current_joint_state[name] = msg.position[i]
                
        self.record_data_flow("joint_states", {
            "timestamp": time.time(),
            "joint_count": len(msg.name)
        })

    def moveit_trajectory_callback(self, msg):
        """处理MoveIt规划轨迹"""
        if not msg.trajectory or not msg.trajectory[0].joint_trajectory.points:
            self.get_logger().warning("收到空的MoveIt轨迹")
            return
            
        trajectory = msg.trajectory[0].joint_trajectory
        
        self.get_logger().info(f"✓ 收到MoveIt规划轨迹: {len(trajectory.joint_names)}关节, {len(trajectory.points)}点")
        self.last_received_trajectory = trajectory
        self.pipeline_status["moveit_planning"] = True
        
        self.record_data_flow("moveit_trajectory", {
            "timestamp": time.time(),
            "joint_names": trajectory.joint_names,
            "points": len(trajectory.points),
            "duration": trajectory.points[-1].time_from_start.sec + trajectory.points[-1].time_from_start.nanosec/1e9
        })

    def record_data_flow(self, source, data):
        """记录数据流信息"""
        self.data_flow.append({
            "source": source,
            "data": data
        })

    def send_pose_goal(self, pose, link_name, planning_group="dual_arm", frame_id="pelvis", wait_for_execution=True):
        """发送位姿目标给MoveIt2"""
        self.get_logger().info(f"发送位姿目标到 {link_name} (规划组: {planning_group})...")
        
        self.get_logger().info("等待MoveGroup Action服务器...")
        if not self.move_group_client.wait_for_server(timeout_sec=10.0):
            self.get_logger().error("MoveGroup Action服务器不可用")
            return False
        
        goal_msg = MoveGroup.Goal()
        
        request = MotionPlanRequest()
        request.group_name = planning_group  # 使用指定的规划组
        request.num_planning_attempts = 10
        request.allowed_planning_time = 10.0
        request.max_velocity_scaling_factor = 0.8
        request.max_acceleration_scaling_factor = 0.8
        
        # ⭐ 关键修复：设置当前关节状态作为规划起点
        if len(self.current_joint_state) > 0:
            start_state = RobotState()
            start_state.joint_state = JointState()
            start_state.joint_state.header.stamp = self.get_clock().now().to_msg()
            start_state.joint_state.name = list(self.current_joint_state.keys())
            start_state.joint_state.position = list(self.current_joint_state.values())
            request.start_state = start_state
            self.get_logger().info(f"✓ 使用当前关节状态作为规划起点 (共{len(self.current_joint_state)}个关节)")
        else:
            self.get_logger().warn("⚠️  没有当前关节状态，MoveIt2将使用默认起始状态")
        
        pose_stamped = PoseStamped()
        pose_stamped.header.frame_id = frame_id
        pose_stamped.pose = pose
        
        position_constraint = PositionConstraint()
        position_constraint.header.frame_id = frame_id
        position_constraint.link_name = link_name
        position_constraint.constraint_region.primitive_poses.append(pose)
        position_constraint.weight = 1.0

        orientation_constraint = OrientationConstraint()
        orientation_constraint.header.frame_id = frame_id
        orientation_constraint.link_name = link_name
        orientation_constraint.orientation = pose.orientation
        # ⭐ 减小姿态容差，提高精度（从0.2减到0.05，约3度）
        orientation_constraint.absolute_x_axis_tolerance = 0.05
        orientation_constraint.absolute_y_axis_tolerance = 0.05
        orientation_constraint.absolute_z_axis_tolerance = 0.05
        orientation_constraint.weight = 1.0

        request.goal_constraints = [Constraints(
            position_constraints=[position_constraint],
            orientation_constraints=[orientation_constraint]
        )]
        
        planning_options = PlanningOptions()
        planning_options.plan_only = False
        planning_options.look_around = False
        # ⭐ 禁用replan - 这可能导致每次规划结果不同
        planning_options.replan = False
        planning_options.replan_attempts = 0

        goal_msg.request = request
        goal_msg.planning_options = planning_options
        
        self.last_sent_goal = {
            "pose": pose,
            "link_name": link_name,
            "timestamp": time.time()
        }
        
        self.get_logger().info("发送MoveGroup请求...")
        
        self.planning_succeeded = False
        self.execution_succeeded = False
        
        goal_future = self.move_group_client.send_goal_async(goal_msg)
        
        if not wait_for_execution:
            self.get_logger().info("请求已发送，不等待结果")
            return True
        
        rclpy.spin_until_future_complete(self, goal_future)
        goal_handle = goal_future.result()
        
        if not goal_handle or not goal_handle.accepted:
            self.get_logger().error("目标被拒绝")
            return False
        
        self.get_logger().info("MoveIt2接受了目标请求")
        
        result_future = goal_handle.get_result_async()
        self.get_logger().info("等待规划和执行结果...")
        
        timeout = 45.0
        start_time = time.time()
        
        while not result_future.done() and time.time() - start_time < timeout:
            rclpy.spin_once(self, timeout_sec=0.1)
        
        if not result_future.done():
            self.get_logger().error("等待MoveIt2结果超时")
            goal_handle.cancel_goal_async()
            return False
        
        result = result_future.result().result
        
        if result.error_code.val == result.error_code.SUCCESS:
            self.get_logger().info("✅ MoveIt2规划和执行成功")
            self.planning_succeeded = True
            self.execution_succeeded = True
            # 在MoveIt2成功后，我们假设控制器已经执行，因为plan_only=False
            self.pipeline_status["controller_execution"] = True
            return True
        else:
            self.get_logger().error(f"❌ MoveIt2规划或执行失败，错误码: {result.error_code.val}")
            return False

    def check_controller_status(self):
        """检查控制器状态"""
        try:
            result = subprocess.run(
                "ros2 control list_controllers",
                shell=True,
                capture_output=True,
                text=True,
                check=True
            )
            
            self.get_logger().info(f"控制器列表:\n{result.stdout}")
            
            if "dual_arm_controller" in result.stdout and "active" in result.stdout:
                self.get_logger().info("✓ dual_arm_controller 已激活")
                return True
            else:
                self.get_logger().error("❌ dual_arm_controller 未找到或未激活")
        except (subprocess.CalledProcessError, FileNotFoundError) as e:
            self.get_logger().error(f"检查控制器状态失败: {e}")
            
        return False

    def run_pipeline_validation(self):
        """运行pipeline验证测试"""
        self.get_logger().info("\n" + "="*50)
        self.get_logger().info("开始G1控制器pipeline验证")
        self.get_logger().info("="*50)
        
        if not self.check_controller_status():
            self.get_logger().error("控制器未就绪，无法进行验证")
            return False
        
        self.get_logger().info("等待接收关节状态...")
        start_time = time.time()
        while len(self.current_joint_state) == 0 and time.time() - start_time < 10.0:
            rclpy.spin_once(self, timeout_sec=0.1)
        
        if len(self.current_joint_state) == 0:
            self.get_logger().error("未接收到关节状态，无法进行验证")
            return False
        
        self.get_logger().info(f"✓ 接收到{len(self.current_joint_state)}个关节状态")
        
        test_scenarios = [
            {
                'name': '左臂前伸测试',
                'description': '测试左臂IK姿规划（controller会输出全部14个关节）',
                'planning_group': 'left_arm',  # 只规划左臂7个关节
                'link_name': 'left_wrist_yaw_link',
                'pose': Pose(
                    position=Point(x=0.35, y=0.25, z=0.3),
                    orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                )
            },
            {
                'name': '右臂侧向测试',
                'description': '测试右臂IK位姿规划（controller会输出全部14个关节）',
                'planning_group': 'right_arm',  # 只规划右臂7个关节
                'link_name': 'right_wrist_yaw_link',
                'pose': Pose(
                    position=Point(x=0.35, y=-0.25, z=0.3),
                    orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                )
            },
        ]
        
        passed_tests = 0
        
        for i, scenario in enumerate(test_scenarios):
            self.get_logger().info(f"\n{'='*50}")
            self.get_logger().info(f"测试场景 {i+1}/{len(test_scenarios)}: {scenario['name']}")
            self.get_logger().info(f"描述: {scenario['description']}")
            
            start_time = time.time()
            
            self.pipeline_status = {
                "moveit_planning": False,
                "controller_execution": False,
                "joint_state_feedback": False
            }
            
            success = self.send_pose_goal(
                scenario['pose'], 
                scenario['link_name'], 
                planning_group=scenario['planning_group'],
                wait_for_execution=True
            )
            
            if success:
                pipeline_complete = all(self.pipeline_status.values())
                
                if pipeline_complete:
                    self.get_logger().info(f"✅ 测试通过：完整pipeline验证成功")
                    passed_tests += 1
                else:
                    self.get_logger().warning(f"测试部分通过: {self.pipeline_status}")
                
                self.test_results[scenario['name']] = {
                    'success': pipeline_complete,
                    'pipeline_status': dict(self.pipeline_status),
                    'duration': time.time() - start_time
                }
            else:
                self.get_logger().error(f"❌ 测试失败")
                self.test_results[scenario['name']] = {
                    'success': False,
                    'pipeline_status': dict(self.pipeline_status),
                    'duration': time.time() - start_time
                }
            
            self.get_logger().info("等待系统稳定...")
            time.sleep(2.0)
            
        self.generate_test_report(passed_tests, len(test_scenarios))
        
        return passed_tests == len(test_scenarios)

    def generate_test_report(self, passed, total):
        """生成测试报告"""
        self.get_logger().info(f"\n{'='*50}")
        self.get_logger().info("G1控制器pipeline验证报告")
        self.get_logger().info(f"{'='*50}")
        
        success_rate = passed / total * 100 if total > 0 else 0
        self.get_logger().info(f"测试通过率: {passed}/{total} ({success_rate:.1f}%)")
        
        self.get_logger().info("\n详细测试结果:")
        for test_name, result in self.test_results.items():
            status = "✅ 通过" if result['success'] else "❌ 失败"
            self.get_logger().info(f"  • {test_name}: {status} ({result['duration']:.1f}秒)")
            
            for stage, status in result['pipeline_status'].items():
                status_str = "✅" if status else "❌"
                self.get_logger().info(f"    - {stage}: {status_str}")
        
        self.get_logger().info("\n数据流分析:")
        flow_stats = {}
        for item in self.data_flow:
            source = item['source']
            if source not in flow_stats:
                flow_stats[source] = 0
            flow_stats[source] += 1
        
        for source, count in flow_stats.items():
            self.get_logger().info(f"  • {source}: 接收了{count}个消息")
        
        self.get_logger().info("\n验证结论:")
        if success_rate >= 80:
            self.get_logger().info("验证成功! G1控制器pipeline工作正常")
        else:
            self.get_logger().warning("验证未完全通过，pipeline可能存在问题")
        
        report_path = os.path.join(self.log_dir, "pipeline_validation_report.txt")
        with open(report_path, "w") as f:
            f.write("G1控制器Pipeline验证报告\n")
            f.write(f"{'='*50}\n")
            f.write(f"测试时间: {time.strftime('%Y-%m-%d %H:%M:%S')}\n")
            f.write(f"测试通过率: {passed}/{total} ({success_rate:.1f}%)\n\n")
            
            f.write("详细测试结果:\n")
            for test_name, result in self.test_results.items():
                status = "通过" if result['success'] else "失败"
                f.write(f"  • {test_name}: {status} ({result['duration']:.1f}秒)\n")
                
                for stage, status in result['pipeline_status'].items():
                    status_str = "✓" if status else "✗"
                    f.write(f"    - {stage}: {status_str}\n")
            
            f.write("\n数据流分析:\n")
            for source, count in flow_stats.items():
                f.write(f"  • {source}: 接收了{count}个消息\n")
            
            f.write("\n验证结论:\n")
            if success_rate >= 80:
                f.write("验证成功! G1控制器pipeline工作正常\n")
            else:
                f.write("验证未完全通过，pipeline可能存在问题\n")
        
        self.get_logger().info(f"详细报告已保存至: {report_path}")

    def interactive_pose_input_mode(self):
        """交互式位姿输入模式 - 在独立终端运行"""
        print("\n" + "="*60)
        print("🤖 G1机器人交互式位姿控制")
        print("="*60)
        print("\n可用命令:")
        print("  left  <x> <y> <z> [qx qy qz qw]  - 控制左臂末端位姿")
        print("  right <x> <y> <z> [qx qy qz qw]  - 控制右臂末端位姿")
        print("  dual  <lx ly lz> <rx ry rz>      - 同时控制双臂位置")
        print("  home                              - 回到初始位置")
        print("  quit / exit                       - 退出")
        print("\n位置单位: 米 (m), 坐标系: pelvis")
        print("四元数默认值: [0, 0, 0, 1] (姿态向下)")
        print("\n示例:")
        print("  left 0.35 0.25 0.3              - 左臂移动到 (0.35, 0.25, 0.3)")
        print("  right 0.35 -0.25 0.3 0 0.707 0 0.707  - 右臂移动并旋转")
        print("  dual 0.3 0.2 0.3 0.3 -0.2 0.3   - 双臂同时移动")
        print("="*60 + "\n")
        
        while rclpy.ok():
            try:
                # 获取用户输入
                user_input = input("输入命令 > ").strip()
                
                if not user_input:
                    continue
                
                parts = user_input.lower().split()
                cmd = parts[0]
                
                if cmd in ['quit', 'exit', 'q']:
                    print("👋 退出交互模式")
                    break
                
                elif cmd == 'home':
                    print("🏠 回到初始位置...")
                    print("⏳ 正在移动左臂...")
                    # 左臂初始位置
                    left_success = self.send_pose_goal(
                        Pose(
                            position=Point(x=0.2, y=0.2, z=0.3),
                            orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                        ),
                        link_name='left_wrist_yaw_link',
                        planning_group='left_arm',
                        wait_for_execution=True
                    )
                    
                    if left_success:
                        print("✅ 左臂已到达初始位置")
                    
                    print("⏳ 正在移动右臂...")
                    # 右臂初始位置
                    right_success = self.send_pose_goal(
                        Pose(
                            position=Point(x=0.2, y=-0.2, z=0.3),
                            orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                        ),
                        link_name='right_wrist_yaw_link',
                        planning_group='right_arm',
                        wait_for_execution=True
                    )
                    
                    if right_success:
                        print("✅ 右臂已到达初始位置")
                    
                    if left_success and right_success:
                        print("✅✅ 双臂已回到初始位置")
                
                elif cmd == 'left':
                    if len(parts) < 4:
                        print("❌ 错误: 需要至少3个坐标参数 (x y z)")
                        continue
                    
                    try:
                        x, y, z = float(parts[1]), float(parts[2]), float(parts[3])
                        
                        # 解析四元数（可选）
                        if len(parts) >= 8:
                            qx, qy, qz, qw = float(parts[4]), float(parts[5]), float(parts[6]), float(parts[7])
                        else:
                            qx, qy, qz, qw = 0.0, 0.0, 0.0, 1.0
                        
                        print(f"🦾 左臂目标位姿: pos=({x:.3f}, {y:.3f}, {z:.3f}), quat=({qx:.3f}, {qy:.3f}, {qz:.3f}, {qw:.3f})")
                        print("⏳ 正在规划和执行，请稍候...")
                        
                        success = self.send_pose_goal(
                            Pose(
                                position=Point(x=x, y=y, z=z),
                                orientation=Quaternion(x=qx, y=qy, z=qz, w=qw)
                            ),
                            link_name='left_wrist_yaw_link',
                            planning_group='left_arm',
                            wait_for_execution=True  # 同步执行，等待完成
                        )
                        
                        if success:
                            print("✅ 左臂已到达目标位置")
                        else:
                            print("❌ 左臂命令执行失败")
                            
                    except ValueError:
                        print("❌ 错误: 无效的数值格式")
                
                elif cmd == 'right':
                    if len(parts) < 4:
                        print("❌ 错误: 需要至少3个坐标参数 (x y z)")
                        continue
                    
                    try:
                        x, y, z = float(parts[1]), float(parts[2]), float(parts[3])
                        
                        # 解析四元数（可选）
                        if len(parts) >= 8:
                            qx, qy, qz, qw = float(parts[4]), float(parts[5]), float(parts[6]), float(parts[7])
                        else:
                            qx, qy, qz, qw = 0.0, 0.0, 0.0, 1.0
                        
                        print(f"🦾 右臂目标位姿: pos=({x:.3f}, {y:.3f}, {z:.3f}), quat=({qx:.3f}, {qy:.3f}, {qz:.3f}, {qw:.3f})")
                        print("⏳ 正在规划和执行，请稍候...")
                        
                        success = self.send_pose_goal(
                            Pose(
                                position=Point(x=x, y=y, z=z),
                                orientation=Quaternion(x=qx, y=qy, z=qz, w=qw)
                            ),
                            link_name='right_wrist_yaw_link',
                            planning_group='right_arm',
                            wait_for_execution=True
                        )
                        
                        if success:
                            print("✅ 右臂已到达目标位置")
                        else:
                            print("❌ 右臂命令执行失败")
                            
                    except ValueError:
                        print("❌ 错误: 无效的数值格式")
                
                elif cmd == 'dual':
                    if len(parts) < 7:
                        print("❌ 错误: 需要6个坐标参数 (lx ly lz rx ry rz)")
                        continue
                    
                    try:
                        lx, ly, lz = float(parts[1]), float(parts[2]), float(parts[3])
                        rx, ry, rz = float(parts[4]), float(parts[5]), float(parts[6])
                        
                        print(f"🦾🦾 双臂目标位姿:")
                        print(f"   左臂: ({lx:.3f}, {ly:.3f}, {lz:.3f})")
                        print(f"   右臂: ({rx:.3f}, {ry:.3f}, {rz:.3f})")
                        print("⏳ 正在规划和执行左臂...")
                        
                        # 发送左臂命令（同步）
                        left_success = self.send_pose_goal(
                            Pose(
                                position=Point(x=lx, y=ly, z=lz),
                                orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                            ),
                            link_name='left_wrist_yaw_link',
                            planning_group='left_arm',
                            wait_for_execution=True
                        )
                        
                        if left_success:
                            print("✅ 左臂已到达目标位置")
                        else:
                            print("❌ 左臂命令执行失败")
                        
                        print("⏳ 正在规划和执行右臂...")
                        
                        # 发送右臂命令（同步）
                        right_success = self.send_pose_goal(
                            Pose(
                                position=Point(x=rx, y=ry, z=rz),
                                orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                            ),
                            link_name='right_wrist_yaw_link',
                            planning_group='right_arm',
                            wait_for_execution=True
                        )
                        
                        if right_success:
                            print("✅ 右臂已到达目标位置")
                        else:
                            print("❌ 右臂命令执行失败")
                        
                        if left_success and right_success:
                            print("✅✅ 双臂已全部到达目标位置")

                        
                    except ValueError:
                        print("❌ 错误: 无效的数值格式")
                
                else:
                    print(f"❌ 未知命令: {cmd}")
                    print("   输入 'left', 'right', 'dual', 'home', 或 'quit'")
                
            except KeyboardInterrupt:
                print("\n\n👋 用户中断，退出交互模式")
                break
            except Exception as e:
                print(f"❌ 错误: {e}")
                import traceback
                traceback.print_exc()


def main():
    parser = argparse.ArgumentParser(description='G1机器人控制Pipeline验证器')
    parser.add_argument('--mode', choices=['test', 'interactive'], default='test',
                       help='运行模式: test=自动测试验证, interactive=交互式位姿控制')
    args = parser.parse_args()
    
    rclpy.init()
    validator = G1PipelineValidator()
    executor = MultiThreadedExecutor()
    executor.add_node(validator)
    
    try:
        executor_thread = Thread(target=executor.spin)
        executor_thread.daemon = True
        executor_thread.start()
        
        time.sleep(1.0)
        
        if args.mode == 'test':
            # 自动测试验证模式
            print("\n🧪 运行自动测试验证模式")
            validator.run_pipeline_validation()
            print("\n按Ctrl+C退出...")
            executor_thread.join()
        
        elif args.mode == 'interactive':
            # 交互式位姿控制模式
            print("\n🎮 启动交互式位姿控制模式")
            print("提示: 请确保MoveIt2和PyBullet已在其他终端启动")
            time.sleep(2.0)  # 等待系统稳定
            validator.interactive_pose_input_mode()
        
    except KeyboardInterrupt:
        print("\n用户中断")
    finally:
        if hasattr(validator, 'physics_client') and validator.physics_client is not None:
            try:
                p.disconnect()
            except:
                pass
        
        validator.log_file.close()
        rclpy.shutdown()

if __name__ == '__main__':
    main()