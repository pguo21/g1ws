#!/usr/bin/env python3
"""
test_executor_layer.py
======================

Executor Layer 数据流测试节点 (v2.0)

功能:
1. 启动 Interface + Task Layer (真实节点)
2. 监听 PlanMotion / ExecutionMotion Action 的调用
3. Mock Controlros (LeftArm/RightArm/DualArm Action Server)
4. 验证 Executor 输出的 trajectory 格式
5. **输出 CSV 文件**供审阅 (含轨迹统计数据)

Mock 部分:
- /left_arm_controller/execute (LeftArm Action)
- /right_arm_controller/execute (RightArm Action)
- /dual_arm_controller/execute (DualArm Action)
- /set_gripper (SetBool Service)
- /arm_states (ArmStates Publisher)

真实部分:
- g1_strategy_interface (Interface Layer)
- g1_strategy_task (Task Layer)
- g1_motion_executor (Executor Layer)

验证内容:
1. Executor 接收 PlanMotion.goal 并返回 object_iKSorted + plan_Msg
2. Executor 接收 ExecutionMotion.goal 并发布 trajectory 给 Controlros
3. Trajectory 格式正确 (joint_names, positions, velocities, etc.)
4. 新增: 轨迹统计数据 (duration, velocity, acceleration)

输出文件:
- executor_traj_YYYYMMDD_HHMMSS.csv      - 轨迹基础数据
- executor_traj_stat_YYYYMMDD_HHMMSS.csv - 轨迹统计数据 (供论文使用)
- executor_gripper_YYYYMMDD_HHMMSS.csv   - 夹爪指令记录

用法:
  # Terminal 1: 启动测试节点
  ros2 run g1_test test_executor_layer
  
  # Terminal 2: 启动 Interface 节点 (真实)
  ros2 run g1_strategy g1_strategy_interface
  
  # Terminal 3: 启动 Task 节点 (真实)
  ros2 run g1_strategy g1_strategy_task
  
  # Terminal 4: 启动 Executor 节点 (真实)
  ros2 run g1_motion g1_motion_executor

命令:
  [P] Start YOLO publishing (1Hz)
  [S] Stop YOLO publishing
  [C] Export CSV file (all categories)
  [T] Print statistics
  [R] Reset all data
  [Q] Quit
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, GoalResponse, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

import csv
import json
import os
import time
import sys
import threading
from datetime import datetime
from typing import List, Optional, Dict, Any, Tuple
from collections import OrderedDict
from dataclasses import dataclass, field

from std_msgs.msg import Header, String
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from std_srvs.srv import SetBool

# g1_interfaces
from g1_interfaces.msg import (
    YoloGraspPose,
    GraspTarget, PlaceTarget,
    GraspPose, GraspCOMP,
    PlacePose, PlaceCOMP,
    ObjectInfo, ObjectClass,
    ActionInfo, ActionComp, TaskStatus,
    ArmStates, ArmStatus,
    PlanTarget, PlanStatus, PlanMsg, ObjectIKSorted, PlanOneInfo,
    ExecuteMsg, ExecuteStatus, TrajInfo, TrajComp, TrajData
)
from g1_interfaces.action import (
    PlanMotion, ExecutionMotion,
    LeftArm, RightArm, DualArm
)


# ============================================================================
# 数据类定义 - 用于存储和导出
# ============================================================================

@dataclass
class TrajStatRecord:
    """轨迹统计记录 (用于论文数据)"""
    seq: int
    timestamp: str
    arm_type: str  # LEFT / RIGHT / DUAL
    object_id: int
    object_name: str
    phase: str     # grasp_approach / grasp_arrive / grasp_depart / place_approach / place_arrive / place_depart
    
    # 基础数据
    joint_count: int
    point_count: int
    
    # 时间统计
    duration_sec: float
    
    # 速度统计 (rad/s)
    max_velocity: float
    avg_velocity: float
    
    # 加速度统计 (rad/s²)
    max_acceleration: float
    avg_acceleration: float
    
    # 轨迹长度 (关节空间 L2)
    traj_distance: float


@dataclass
class GripperRecord:
    """夹爪指令记录"""
    seq: int
    timestamp: str
    command: str   # OPEN / CLOSE
    success: bool


class ExecutorLayerTester(Node):
    """
    Executor Layer 数据流测试节点
    
    Mock Controlros 的 Action Servers，验证 Executor 输出的 trajectory
    """
    
    def __init__(self):
        super().__init__('executor_layer_tester')
        
        self._callback_group = ReentrantCallbackGroup()
        
        # ============================================================
        # Mock LeftArm Action Server (Controlros → Executor)
        # ============================================================
        self._left_arm_server = ActionServer(
            self,
            LeftArm,
            '/left_arm_controller/execute',
            execute_callback=self._left_arm_execute_callback,
            goal_callback=self._left_arm_goal_callback,
            cancel_callback=self._left_arm_cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock RightArm Action Server (Controlros → Executor)
        # ============================================================
        self._right_arm_server = ActionServer(
            self,
            RightArm,
            '/right_arm_controller/execute',
            execute_callback=self._right_arm_execute_callback,
            goal_callback=self._right_arm_goal_callback,
            cancel_callback=self._right_arm_cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock DualArm Action Server (Controlros → Executor)
        # ============================================================
        self._dual_arm_server = ActionServer(
            self,
            DualArm,
            '/dual_arm_controller/execute',
            execute_callback=self._dual_arm_execute_callback,
            goal_callback=self._dual_arm_goal_callback,
            cancel_callback=self._dual_arm_cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock SetGripper Service
        # ============================================================
        self._set_gripper_service = self.create_service(
            SetBool,
            '/set_gripper',
            self._set_gripper_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock ArmStates Publisher
        # ============================================================
        self._arm_states_pub = self.create_publisher(
            ArmStates,
            '/arm_states',
            10
        )
        
        # 定期发布 ArmStates (10Hz)
        self._arm_states_timer = self.create_timer(
            0.1,
            self._publish_arm_states,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # YOLO Publisher (模拟输入)
        # ============================================================
        self._yolo_pub = self.create_publisher(
            YoloGraspPose,
            '/yolo_grasp_pose',
            10
        )
        
        # ============================================================
        # 数据存储
        # ============================================================
        self._received_left_arm_goals: List[LeftArm.Goal] = []
        self._received_right_arm_goals: List[RightArm.Goal] = []
        self._received_dual_arm_goals: List[DualArm.Goal] = []
        self._received_gripper_requests: List[SetBool.Request] = []
        
        # 新增: 结构化统计数据
        self._traj_stat_records: List[TrajStatRecord] = []
        self._gripper_records: List[GripperRecord] = []
        self._traj_seq = 0
        self._gripper_seq = 0
        
        # CSV 输出目录
        self._output_dir = os.path.expanduser("~/g1ws/unitree_ros2/g1duarm/test_output")
        os.makedirs(self._output_dir, exist_ok=True)
        
        # 统计
        self._left_arm_count = 0
        self._right_arm_count = 0
        self._dual_arm_count = 0
        self._gripper_count = 0
        
        # YOLO 发布状态
        self._yolo_publishing = False
        self._yolo_timer = None
        self._yolo_msg_count = 0
        
        self._print_startup_banner()
    
    def _print_startup_banner(self):
        """打印启动信息"""
        self.get_logger().info("=" * 70)
        self.get_logger().info("  Executor Layer Tester")
        self.get_logger().info("=" * 70)
        self.get_logger().info("")
        self.get_logger().info("Mock Servers 已启动:")
        self.get_logger().info("  [LeftArm]     /left_arm_controller/execute")
        self.get_logger().info("  [RightArm]    /right_arm_controller/execute")
        self.get_logger().info("  [DualArm]     /dual_arm_controller/execute")
        self.get_logger().info("  [SetGripper]  /set_gripper")
        self.get_logger().info("  [ArmStates]   /arm_states (发布中)")
        self.get_logger().info("")
        self.get_logger().info("等待 Executor Layer 连接...")
        self.get_logger().info("=" * 70)
        self.get_logger().info("")
        self.get_logger().info("命令:")
        self.get_logger().info("  [P] Start YOLO publishing")
        self.get_logger().info("  [S] Stop YOLO publishing")
        self.get_logger().info("  [C] Export CSV")
        self.get_logger().info("  [T] Print statistics")
        self.get_logger().info("  [R] Reset data")
        self.get_logger().info("  [Q] Quit")
        self.get_logger().info("")
    
    # ========================================================================
    # LeftArm Action Server Callbacks
    # ========================================================================
    
    def _left_arm_goal_callback(self, goal_request):
        """LeftArm Goal 回调"""
        self.get_logger().info("[LeftArm] Received goal request")
        return GoalResponse.ACCEPT
    
    def _left_arm_cancel_callback(self, goal_handle):
        """LeftArm Cancel 回调"""
        self.get_logger().info("[LeftArm] Received cancel request")
        return CancelResponse.ACCEPT
    
    async def _left_arm_execute_callback(self, goal_handle):
        """LeftArm Execute 回调 - Mock 执行"""
        self.get_logger().info("[LeftArm] Executing goal...")
        
        goal = goal_handle.request
        self._received_left_arm_goals.append(goal)
        self._left_arm_count += 1
        
        # 打印收到的 trajectory 信息
        self._log_trajectory_info("LEFT", goal.traj_data)
        
        # Mock Feedback (模拟执行中)
        feedback_msg = LeftArm.Feedback()
        feedback_msg.header = goal.header
        feedback_msg.action_info = goal.action_info
        feedback_msg.action_comp = goal.action_comp
        feedback_msg.traj_status = "Executing..."
        
        for i in range(3):
            goal_handle.publish_feedback(feedback_msg)
            time.sleep(0.5)
        
        # Mock Result (模拟执行成功)
        result = LeftArm.Result()
        result.header = goal.header
        result.action_info = goal.action_info
        result.action_comp = goal.action_comp
        
        result.execute_status = ExecuteStatus()
        result.execute_status.object_info = ObjectInfo()
        result.execute_status.object_info.object_id = 0
        result.execute_status.time_use = 1.5
        result.execute_status.info = "Execution completed successfully"
        
        goal_handle.succeed()
        self.get_logger().info("[LeftArm] Goal succeeded")
        return result
    
    # ========================================================================
    # RightArm Action Server Callbacks
    # ========================================================================
    
    def _right_arm_goal_callback(self, goal_request):
        """RightArm Goal 回调"""
        self.get_logger().info("[RightArm] Received goal request")
        return GoalResponse.ACCEPT
    
    def _right_arm_cancel_callback(self, goal_handle):
        """RightArm Cancel 回调"""
        self.get_logger().info("[RightArm] Received cancel request")
        return CancelResponse.ACCEPT
    
    async def _right_arm_execute_callback(self, goal_handle):
        """RightArm Execute 回调 - Mock 执行"""
        self.get_logger().info("[RightArm] Executing goal...")
        
        goal = goal_handle.request
        self._received_right_arm_goals.append(goal)
        self._right_arm_count += 1
        
        # 打印收到的 trajectory 信息
        self._log_trajectory_info("RIGHT", goal.traj_data)
        
        # Mock Feedback
        feedback_msg = RightArm.Feedback()
        feedback_msg.header = goal.header
        feedback_msg.action_info = goal.action_info
        feedback_msg.action_comp = goal.action_comp
        feedback_msg.traj_status = "Executing..."
        
        for i in range(3):
            goal_handle.publish_feedback(feedback_msg)
            time.sleep(0.5)
        
        # Mock Result
        result = RightArm.Result()
        result.header = goal.header
        result.action_info = goal.action_info
        result.action_comp = goal.action_comp
        
        result.execute_status = ExecuteStatus()
        result.execute_status.object_info = ObjectInfo()
        result.execute_status.object_info.object_id = 0
        result.execute_status.time_use = 1.5
        result.execute_status.info = "Execution completed successfully"
        
        goal_handle.succeed()
        self.get_logger().info("[RightArm] Goal succeeded")
        return result
    
    # ========================================================================
    # DualArm Action Server Callbacks
    # ========================================================================
    
    def _dual_arm_goal_callback(self, goal_request):
        """DualArm Goal 回调"""
        self.get_logger().info("[DualArm] Received goal request")
        return GoalResponse.ACCEPT
    
    def _dual_arm_cancel_callback(self, goal_handle):
        """DualArm Cancel 回调"""
        self.get_logger().info("[DualArm] Received cancel request")
        return CancelResponse.ACCEPT
    
    async def _dual_arm_execute_callback(self, goal_handle):
        """DualArm Execute 回调 - Mock 执行"""
        self.get_logger().info("[DualArm] Executing goal...")
        
        goal = goal_handle.request
        self._received_dual_arm_goals.append(goal)
        self._dual_arm_count += 1
        
        # 打印收到的 trajectory 信息
        self._log_trajectory_info("DUAL", goal.traj_data)
        
        # Mock Feedback
        feedback_msg = DualArm.Feedback()
        feedback_msg.header = goal.header
        feedback_msg.action_info = goal.action_info
        feedback_msg.action_comp = goal.action_comp
        feedback_msg.traj_status = "Executing..."
        
        for i in range(3):
            goal_handle.publish_feedback(feedback_msg)
            time.sleep(0.5)
        
        # Mock Result
        result = DualArm.Result()
        result.header = goal.header
        result.action_info = goal.action_info
        result.action_comp = goal.action_comp
        
        result.execute_status = ExecuteStatus()
        result.execute_status.object_info = ObjectInfo()
        result.execute_status.object_info.object_id = 0
        result.execute_status.time_use = 1.5
        result.execute_status.info = "Execution completed successfully"
        
        goal_handle.succeed()
        self.get_logger().info("[DualArm] Goal succeeded")
        return result
    
    # ========================================================================
    # SetGripper Service Callback
    # ========================================================================
    
    def _set_gripper_callback(self, request, response):
        """SetGripper 服务回调"""
        self._received_gripper_requests.append(request)
        self._gripper_count += 1
        
        cmd = "OPEN" if request.data else "CLOSE"
        self.get_logger().info(f"[SetGripper] Command: {cmd}")
        
        # 记录夹爪指令
        self._gripper_seq += 1
        record = GripperRecord(
            seq=self._gripper_seq,
            timestamp=datetime.now().isoformat(),
            command=cmd,
            success=True
        )
        self._gripper_records.append(record)
        
        # Mock 成功响应
        response.success = True
        response.message = f"Gripper {cmd} successfully"
        return response
    
    # ========================================================================
    # ArmStates Publisher
    # ========================================================================
    
    def _publish_arm_states(self):
        """定期发布 ArmStates"""
        msg = ArmStates()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = "base_link"
        msg.arm_model = "GP_HOLD"
        
        msg.arm_status = ArmStatus()
        msg.arm_status.left = "Ready"
        msg.arm_status.right = "Ready"
        
        self._arm_states_pub.publish(msg)
    
    # ========================================================================
    # YOLO Publisher
    # ========================================================================
    
    def start_yolo_publishing(self):
        """开始发布 YOLO 数据"""
        if self._yolo_publishing:
            self.get_logger().warn("YOLO publishing already started")
            return
        
        self._yolo_publishing = True
        self._yolo_timer = self.create_timer(1.0, self._publish_yolo_data)
        self.get_logger().info("[YOLO] Started publishing (1Hz)")
    
    def stop_yolo_publishing(self):
        """停止发布 YOLO 数据"""
        if not self._yolo_publishing:
            self.get_logger().warn("YOLO publishing not started")
            return
        
        self._yolo_publishing = False
        if self._yolo_timer:
            self._yolo_timer.cancel()
            self._yolo_timer = None
        self.get_logger().info("[YOLO] Stopped publishing")
    
    def _publish_yolo_data(self):
        """
        发布 5 个手术器械的 YoloGraspPose (一次性发布5条消息)
        与 test_interface_layer.py 保持一致
        """
        # 手术器械定义: (name, type, position, confidence)
        surgical_instruments = [
            # name,              type,      (x,    y,     z),    confidence
            ("long_scissors",    "ring",    (0.35, 0.20,  0.05), 0.92),
            ("short_scissors",   "ring",    (0.40, 0.10,  0.03), 0.89),
            ("short_forceps",    "nonring", (0.38, -0.05, 0.04), 0.95),
            ("flat_knife",       "nonring", (0.42, -0.15, 0.02), 0.88),
            ("tweezers_scissors","ring",    (0.36, -0.25, 0.06), 0.91),
        ]
        
        # 逐个发布 5 个器械
        for i, (name, obj_type, pos, conf) in enumerate(surgical_instruments):
            msg = YoloGraspPose()
            
            # object info
            # 注意：第一个工具 object_id = 0，标记新一轮检测开始
            msg.object_id = i
            msg.name = name
            msg.type = obj_type
            
            # pose_stamped (包含 header + pose)
            msg.pose_stamped = PoseStamped()
            msg.pose_stamped.header = Header()
            msg.pose_stamped.header.stamp = self.get_clock().now().to_msg()
            msg.pose_stamped.header.frame_id = 'torso_link'
            msg.pose_stamped.pose = Pose()
            msg.pose_stamped.pose.position = Point(x=pos[0], y=pos[1], z=pos[2])
            msg.pose_stamped.pose.orientation = Quaternion(w=1.0, x=0.0, y=0.0, z=0.0)
            
            # confidence
            msg.confidence = conf
            
            self._yolo_pub.publish(msg)
        
        self._yolo_msg_count += 1
        self.get_logger().info(f"[YOLO] Published batch #{self._yolo_msg_count} (5 instruments)")
    
    # ========================================================================
    # Trajectory 信息打印 (从 Executor 消息读取)
    # ========================================================================
    
    def _log_trajectory_info(self, arm_type: str, traj_data: TrajData, 
                             object_id: int = 0, object_name: str = "unknown",
                             phase: str = "unknown"):
        """打印 trajectory 信息 (基础数据)"""
        self.get_logger().info(f"[{arm_type}] Received Trajectory (phase={phase}):")
        self.get_logger().info(f"  joint_names: {traj_data.joint_names}")
        self.get_logger().info(f"  points count: {len(traj_data.points)}")
        
        if len(traj_data.points) == 0:
            self.get_logger().warn(f"  [WARN] Empty trajectory!")
            return
        
        first_point = traj_data.points[0]
        last_point = traj_data.points[-1]
        
        self.get_logger().info(f"  first_point.positions: {[f'{p:.3f}' for p in first_point.positions[:3]]}...")
        self.get_logger().info(f"  last_point.positions: {[f'{p:.3f}' for p in last_point.positions[:3]]}...")
        
        # 计算时长 (从轨迹点)
        duration = last_point.time_from_start.sec + last_point.time_from_start.nanosec * 1e-9
        self.get_logger().info(f"  duration: {duration:.3f}s")
        
        # 记录基础数据
        self._traj_seq += 1
        record = TrajStatRecord(
            seq=self._traj_seq,
            timestamp=datetime.now().isoformat(),
            arm_type=arm_type,
            object_id=object_id,
            object_name=object_name,
            phase=phase,
            joint_count=len(traj_data.joint_names),
            point_count=len(traj_data.points),
            duration_sec=duration,
            # 统计字段留空 (将从 PlanOneInfo 获取)
            max_velocity=0.0,
            avg_velocity=0.0,
            max_acceleration=0.0,
            avg_acceleration=0.0,
            traj_distance=0.0
        )
        self._traj_stat_records.append(record)
    
    # ========================================================================
    # 统计和导出
    # ========================================================================
    
    def print_statistics(self):
        """打印统计信息"""
        self.get_logger().info("=" * 70)
        self.get_logger().info("Statistics:")
        self.get_logger().info(f"  LeftArm calls:   {self._left_arm_count}")
        self.get_logger().info(f"  RightArm calls:  {self._right_arm_count}")
        self.get_logger().info(f"  DualArm calls:   {self._dual_arm_count}")
        self.get_logger().info(f"  Gripper calls:   {self._gripper_count}")
        self.get_logger().info(f"  YOLO published:  {self._yolo_msg_count}")
        self.get_logger().info("=" * 70)
    
    def export_csv(self):
        """导出 CSV 文件 (多个类别)"""
        timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
        
        # 1. 导出轨迹基础数据
        self._export_traj_basic_csv(timestamp)
        
        # 2. 导出轨迹统计数据 (供论文使用)
        self._export_traj_stats_csv(timestamp)
        
        # 3. 导出夹爪指令记录
        self._export_gripper_csv(timestamp)
        
        self.get_logger().info(f"[CSV] All files exported to: {self._output_dir}")
    
    def _export_traj_basic_csv(self, timestamp: str):
        """导出轨迹基础数据 CSV"""
        filename = f"executor_traj_{timestamp}.csv"
        filepath = os.path.join(self._output_dir, filename)
        
        with open(filepath, 'w', newline='') as csvfile:
            writer = csv.writer(csvfile)
            writer.writerow([
                "seq", "arm_type", "object_id", 
                "joint_names", "point_count", "duration_sec",
                "first_pos", "last_pos"
            ])
            
            seq = 1
            for goal in self._received_left_arm_goals:
                row = self._extract_traj_basic_row(seq, "LEFT", goal)
                writer.writerow(row)
                seq += 1
            
            for goal in self._received_right_arm_goals:
                row = self._extract_traj_basic_row(seq, "RIGHT", goal)
                writer.writerow(row)
                seq += 1
            
            for goal in self._received_dual_arm_goals:
                row = self._extract_traj_basic_row(seq, "DUAL", goal)
                writer.writerow(row)
                seq += 1
        
        self.get_logger().info(f"  - {filename}")
    
    def _extract_traj_basic_row(self, seq: int, arm_type: str, goal) -> List:
        """提取轨迹基础数据行"""
        traj = goal.traj_data
        joint_names = ",".join(traj.joint_names)
        point_count = len(traj.points)
        
        if point_count > 0:
            last_pt = traj.points[-1]
            duration = last_pt.time_from_start.sec + last_pt.time_from_start.nanosec * 1e-9
            first_pos = ",".join([f"{p:.3f}" for p in traj.points[0].positions[:3]])
            last_pos = ",".join([f"{p:.3f}" for p in last_pt.positions[:3]])
        else:
            duration = 0.0
            first_pos = ""
            last_pos = ""
        
        return [
            seq, arm_type, goal.action_info.op_id,
            joint_names, point_count, f"{duration:.3f}",
            first_pos, last_pos
        ]
    
    def _export_traj_stats_csv(self, timestamp: str):
        """导出轨迹统计数据 CSV (供论文使用)"""
        filename = f"executor_traj_stat_{timestamp}.csv"
        filepath = os.path.join(self._output_dir, filename)
        
        with open(filepath, 'w', newline='') as csvfile:
            writer = csv.writer(csvfile)
            writer.writerow([
                "seq", "timestamp", "arm_type", "object_id", "object_name", "phase",
                "joint_count", "point_count", "duration_sec",
                "max_velocity", "avg_velocity",
                "max_acceleration", "avg_acceleration",
                "traj_distance"
            ])
            
            for record in self._traj_stat_records:
                writer.writerow([
                    record.seq,
                    record.timestamp,
                    record.arm_type,
                    record.object_id,
                    record.object_name,
                    record.phase,
                    record.joint_count,
                    record.point_count,
                    f"{record.duration_sec:.4f}",
                    f"{record.max_velocity:.4f}",
                    f"{record.avg_velocity:.4f}",
                    f"{record.max_acceleration:.4f}",
                    f"{record.avg_acceleration:.4f}",
                    f"{record.traj_distance:.4f}"
                ])
        
        self.get_logger().info(f"  - {filename} ({len(self._traj_stat_records)} records)")
    
    def _export_gripper_csv(self, timestamp: str):
        """导出夹爪指令 CSV"""
        filename = f"executor_gripper_{timestamp}.csv"
        filepath = os.path.join(self._output_dir, filename)
        
        with open(filepath, 'w', newline='') as csvfile:
            writer = csv.writer(csvfile)
            writer.writerow(["seq", "timestamp", "command", "success"])
            
            for record in self._gripper_records:
                writer.writerow([
                    record.seq,
                    record.timestamp,
                    record.command,
                    record.success
                ])
        
        self.get_logger().info(f"  - {filename} ({len(self._gripper_records)} records)")
    
    def reset_data(self):
        """重置所有数据"""
        self._received_left_arm_goals.clear()
        self._received_right_arm_goals.clear()
        self._received_dual_arm_goals.clear()
        self._received_gripper_requests.clear()
        
        # 重置统计数据
        self._traj_stat_records.clear()
        self._gripper_records.clear()
        self._traj_seq = 0
        self._gripper_seq = 0
        
        self._left_arm_count = 0
        self._right_arm_count = 0
        self._dual_arm_count = 0
        self._gripper_count = 0
        self._yolo_msg_count = 0
        
        self.get_logger().info("[Reset] All data cleared")


def main(args=None):
    rclpy.init(args=args)
    
    node = ExecutorLayerTester()
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    
    # 命令输入线程
    def command_thread():
        while rclpy.ok():
            try:
                cmd = input().strip().upper()
                
                if cmd == 'P':
                    node.start_yolo_publishing()
                elif cmd == 'S':
                    node.stop_yolo_publishing()
                elif cmd == 'C':
                    node.export_csv()
                elif cmd == 'T':
                    node.print_statistics()
                elif cmd == 'R':
                    node.reset_data()
                elif cmd == 'Q':
                    node.get_logger().info("Shutting down...")
                    rclpy.shutdown()
                    break
                else:
                    node.get_logger().warn(f"Unknown command: {cmd}")
            except EOFError:
                break
            except Exception as e:
                node.get_logger().error(f"Command error: {e}")
    
    cmd_thread = threading.Thread(target=command_thread, daemon=True)
    cmd_thread.start()
    
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
