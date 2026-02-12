#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
G1 机器人交互式位姿控制节点

基于 test_pipeline/g1_validator.py 的交互逻辑
允许用户手动输入末端执行器的位姿来控制 G1 双臂

使用方法:
  ros2 run g1_control_py interactive_pose_control

命令示例:
  left 0.35 0.25 0.3              - 左臂移动到指定位置
  right 0.35 -0.25 0.3            - 右臂移动到指定位置
  dual 0.3 0.2 0.3 0.3 -0.2 0.3   - 双臂同时移动
  home                             - 回到初始位置
  quit                             - 退出

作者: GitHub Copilot
日期: 2025-10-27
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from rclpy.callback_groups import ReentrantCallbackGroup

from geometry_msgs.msg import Pose, Point, Quaternion
from moveit_msgs.action import MoveGroup
from moveit_msgs.msg import (
    MotionPlanRequest, Constraints, PlanningOptions,
    JointConstraint, PositionConstraint, OrientationConstraint,
    RobotState
)
from sensor_msgs.msg import JointState


class InteractivePoseControl(Node):
    def __init__(self):
        """初始化交互式位姿控制节点"""
        super().__init__('interactive_pose_control')
        
        self.callback_group = ReentrantCallbackGroup()
        
        # 当前关节状态
        self.current_joint_state = {}
        
        # MoveGroup Action 客户端
        self.move_group_client = ActionClient(
            self, 
            MoveGroup, 
            '/move_action',
            callback_group=self.callback_group
        )
        
        # 订阅关节状态
        self.joint_state_sub = self.create_subscription(
            JointState,
            '/joint_states',
            self.joint_state_callback,
            10,
            callback_group=self.callback_group
        )
        
        self.get_logger().info("🤖 交互式位姿控制节点已启动")
        self.get_logger().info("⏳ 等待 MoveGroup Action 服务器...")
        
        # 等待 MoveGroup
        if not self.move_group_client.wait_for_server(timeout_sec=10.0):
            self.get_logger().error("❌ MoveGroup Action 服务器不可用")
            return
        
        self.get_logger().info("✅ MoveGroup Action 服务器已连接")
        
        # 等待关节状态
        self.get_logger().info("⏳ 等待关节状态...")
        import time
        timeout = 10.0
        start = time.time()
        while len(self.current_joint_state) == 0 and time.time() - start < timeout:
            rclpy.spin_once(self, timeout_sec=0.1)
        
        if len(self.current_joint_state) > 0:
            self.get_logger().info(f"✅ 接收到 {len(self.current_joint_state)} 个关节状态")
        else:
            self.get_logger().warning("⚠️  未接收到关节状态")

    def joint_state_callback(self, msg):
        """更新当前关节状态"""
        for i, name in enumerate(msg.name):
            if i < len(msg.position):
                self.current_joint_state[name] = msg.position[i]

    def send_pose_goal(self, pose, link_name, planning_group, frame_id="pelvis"):
        """
        发送位姿目标到 MoveIt2
        
        Args:
            pose: 目标位姿 (geometry_msgs/Pose)
            link_name: 末端执行器链接名称
            planning_group: 规划组名称 (left_arm, right_arm, dual_arm)
            frame_id: 参考坐标系 (默认: pelvis)
        
        Returns:
            bool: 成功返回 True
        """
        self.get_logger().info(f"📍 发送位姿目标: {link_name} @ {planning_group}")
        
        # 创建 MoveGroup 目标
        goal_msg = MoveGroup.Goal()
        
        request = MotionPlanRequest()
        request.group_name = planning_group
        request.num_planning_attempts = 10
        request.allowed_planning_time = 10.0
        request.max_velocity_scaling_factor = 0.5  # 安全起见降低速度
        request.max_acceleration_scaling_factor = 0.5
        
        # 使用当前关节状态作为起点
        if len(self.current_joint_state) > 0:
            start_state = RobotState()
            start_state.joint_state = JointState()
            start_state.joint_state.header.stamp = self.get_clock().now().to_msg()
            start_state.joint_state.name = list(self.current_joint_state.keys())
            start_state.joint_state.position = list(self.current_joint_state.values())
            request.start_state = start_state
        
        # 位置约束
        position_constraint = PositionConstraint()
        position_constraint.header.frame_id = frame_id
        position_constraint.link_name = link_name
        position_constraint.constraint_region.primitive_poses.append(pose)
        position_constraint.weight = 1.0

        # 姿态约束
        orientation_constraint = OrientationConstraint()
        orientation_constraint.header.frame_id = frame_id
        orientation_constraint.link_name = link_name
        orientation_constraint.orientation = pose.orientation
        orientation_constraint.absolute_x_axis_tolerance = 0.05  # 约 3 度
        orientation_constraint.absolute_y_axis_tolerance = 0.05
        orientation_constraint.absolute_z_axis_tolerance = 0.05
        orientation_constraint.weight = 1.0

        request.goal_constraints = [Constraints(
            position_constraints=[position_constraint],
            orientation_constraints=[orientation_constraint]
        )]
        
        # 规划选项
        planning_options = PlanningOptions()
        planning_options.plan_only = False  # 直接执行
        planning_options.look_around = False
        planning_options.replan = False
        planning_options.replan_attempts = 0

        goal_msg.request = request
        goal_msg.planning_options = planning_options
        
        # 发送目标
        self.get_logger().info("⏳ 发送 MoveGroup 请求...")
        goal_future = self.move_group_client.send_goal_async(goal_msg)
        
        rclpy.spin_until_future_complete(self, goal_future)
        goal_handle = goal_future.result()
        
        if not goal_handle or not goal_handle.accepted:
            self.get_logger().error("❌ 目标被拒绝")
            return False
        
        self.get_logger().info("✅ MoveIt2 接受目标，等待结果...")
        
        # 等待结果
        result_future = goal_handle.get_result_async()
        
        timeout = 45.0
        import time
        start_time = time.time()
        
        while not result_future.done() and time.time() - start_time < timeout:
            rclpy.spin_once(self, timeout_sec=0.1)
        
        if not result_future.done():
            self.get_logger().error("⏱️  等待结果超时")
            goal_handle.cancel_goal_async()
            return False
        
        result = result_future.result().result
        
        if result.error_code.val == result.error_code.SUCCESS:
            self.get_logger().info("✅ 执行成功!")
            return True
        else:
            self.get_logger().error(f"❌ 执行失败，错误码: {result.error_code.val}")
            return False

    def interactive_mode(self):
        """交互式位姿输入模式"""
        print("\n" + "="*60)
        print("🤖 G1 机器人交互式位姿控制")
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
                    
                    # 左臂初始位置
                    print("⏳ 移动左臂...")
                    left_success = self.send_pose_goal(
                        Pose(
                            position=Point(x=0.2, y=0.2, z=0.3),
                            orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                        ),
                        link_name='left_wrist_yaw_link',
                        planning_group='left_arm'
                    )
                    
                    # 右臂初始位置
                    print("⏳ 移动右臂...")
                    right_success = self.send_pose_goal(
                        Pose(
                            position=Point(x=0.2, y=-0.2, z=0.3),
                            orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                        ),
                        link_name='right_wrist_yaw_link',
                        planning_group='right_arm'
                    )
                    
                    if left_success and right_success:
                        print("✅ 双臂已回到初始位置")
                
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
                        
                        print(f"🦾 左臂目标: pos=({x:.3f}, {y:.3f}, {z:.3f}), quat=({qx:.3f}, {qy:.3f}, {qz:.3f}, {qw:.3f})")
                        
                        success = self.send_pose_goal(
                            Pose(
                                position=Point(x=x, y=y, z=z),
                                orientation=Quaternion(x=qx, y=qy, z=qz, w=qw)
                            ),
                            link_name='left_wrist_yaw_link',
                            planning_group='left_arm'
                        )
                        
                        if not success:
                            print("❌ 左臂命令失败")
                            
                    except ValueError:
                        print("❌ 错误: 无效的数值格式")
                
                elif cmd == 'right':
                    if len(parts) < 4:
                        print("❌ 错误: 需要至少3个坐标参数 (x y z)")
                        continue
                    
                    try:
                        x, y, z = float(parts[1]), float(parts[2]), float(parts[3])
                        
                        if len(parts) >= 8:
                            qx, qy, qz, qw = float(parts[4]), float(parts[5]), float(parts[6]), float(parts[7])
                        else:
                            qx, qy, qz, qw = 0.0, 0.0, 0.0, 1.0
                        
                        print(f"🦾 右臂目标: pos=({x:.3f}, {y:.3f}, {z:.3f}), quat=({qx:.3f}, {qy:.3f}, {qz:.3f}, {qw:.3f})")
                        
                        success = self.send_pose_goal(
                            Pose(
                                position=Point(x=x, y=y, z=z),
                                orientation=Quaternion(x=qx, y=qy, z=qz, w=qw)
                            ),
                            link_name='right_wrist_yaw_link',
                            planning_group='right_arm'
                        )
                        
                        if not success:
                            print("❌ 右臂命令失败")
                            
                    except ValueError:
                        print("❌ 错误: 无效的数值格式")
                
                elif cmd == 'dual':
                    if len(parts) < 7:
                        print("❌ 错误: 需要6个坐标参数 (lx ly lz rx ry rz)")
                        continue
                    
                    try:
                        lx, ly, lz = float(parts[1]), float(parts[2]), float(parts[3])
                        rx, ry, rz = float(parts[4]), float(parts[5]), float(parts[6])
                        
                        print(f"🦾🦾 双臂目标:")
                        print(f"   左臂: ({lx:.3f}, {ly:.3f}, {lz:.3f})")
                        print(f"   右臂: ({rx:.3f}, {ry:.3f}, {rz:.3f})")
                        
                        # 左臂
                        print("⏳ 移动左臂...")
                        left_success = self.send_pose_goal(
                            Pose(
                                position=Point(x=lx, y=ly, z=lz),
                                orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                            ),
                            link_name='left_wrist_yaw_link',
                            planning_group='left_arm'
                        )
                        
                        # 右臂
                        print("⏳ 移动右臂...")
                        right_success = self.send_pose_goal(
                            Pose(
                                position=Point(x=rx, y=ry, z=rz),
                                orientation=Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
                            ),
                            link_name='right_wrist_yaw_link',
                            planning_group='right_arm'
                        )
                        
                        if left_success and right_success:
                            print("✅ 双臂已到达目标位置")
                        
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


def main(args=None):
    rclpy.init(args=args)
    node = InteractivePoseControl()
    
    try:
        print("\n🎮 启动交互式位姿控制模式")
        print("提示: 请确保已启动 g1_real_robot.launch.py\n")
        import time
        time.sleep(1.0)
        node.interactive_mode()
        
    except KeyboardInterrupt:
        print("\n👋 用户中断")
    finally:
        try:
            node.destroy_node()
        except:
            pass
        try:
            if rclpy.ok():
                rclpy.shutdown()
        except:
            pass


if __name__ == '__main__':
    main()
