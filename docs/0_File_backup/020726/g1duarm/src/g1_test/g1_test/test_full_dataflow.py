#!/usr/bin/env python3
"""
test_full_dataflow.py
=====================

Interface → Task → Executor 三层联合数据流测试

功能:
1. 订阅所有 Debug Topics (Interface/Task/Executor)
2. 发布 5 个手术器械的 YoloGraspPose
3. 验证完整数据流: Interface → Task → Executor
4. Mock ControlROS (替代真实执行)
5. 输出完整数据流 CSV 报告

Debug Topics 订阅:
  Task Layer:
    - /task_debug                 - 轻量级事件通知
    - /task_debug/bulk_data       - 大数据 (gTi[], workzone poses)
    - /task_debug/plan_motion_goal
    - /task_debug/plan_motion_result
    - /task_debug/execution_motion_goal
    - /task_debug/execution_motion_result
    
  Executor Layer:
    - /executor_debug/init_stage
    - /executor_debug/evaluate_stage
    - /executor_debug/execution

Mock Servers:
  - /left_arm_controller/execute  (LeftArm Action)
  - /right_arm_controller/execute (RightArm Action)
  - /dual_arm_controller/execute  (DualArm Action)
  - /set_gripper (SetBool Service)
  - /arm_states (ArmStates Publisher)

手术器械测试数据:
  - 长剪刀 (long_scissors)     - type: ring     - pos: (0.35, 0.20, 0.015)
  - 短剪刀 (short_scissors)    - type: ring     - pos: (0.41, 0.10, 0.015)
  - 短手术钳 (short_forceps)   - type: nonring  - pos: (0.31, -0.05, 0.015)
  - 平刀 (flat_knife)          - type: nonring  - pos: (0.22, -0.15, 0.015)
  - 镊子剪 (tweezers_scissors) - type: ring     - pos: (0.26, -0.25, 0.015)

Place Spot (from placeSpots.yaml):
  - ring    → default_place_1 (0.20, -0.20, 0.015)
  - nonring → default_place_2 (0.20, 0.20, 0.015)

用法:
  # Terminal 1: 启动 Executor (真实)
  g1 start   # 或 ros2 run g1_motion g1_motion_executor
  
  # Terminal 2: 启动 Task Layer (真实)
  ros2 run g1_strategy g1_strategy_task
  
  # Terminal 3: 启动 Interface Layer (真实)
  ros2 run g1_strategy g1_strategy_interface
  
  # Terminal 4: 启动联合测试节点
  ros2 run g1_test test_full_dataflow
  
  # 然后在 Interface 终端输入: AUTO, armNum=1, task=GRASP_PLACE

命令:
  [P] Start YOLO publishing (1Hz)
  [S] Stop YOLO publishing
  [C] Export CSV report (all debug data)
  [T] Print statistics
  [D] Print last 10 debug events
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
import sys
import time
import threading
from datetime import datetime
from typing import List, Dict, Any, Optional
from dataclasses import dataclass, field
from collections import OrderedDict

from std_msgs.msg import Header, String
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from std_srvs.srv import SetBool

# g1_interfaces
from g1_interfaces.msg import (
    YoloGraspPose,
    ArmStates, ArmStatus
)
from g1_interfaces.action import LeftArm, RightArm, DualArm


# ============================================================================
# 数据类定义
# ============================================================================

@dataclass
class DebugEvent:
    """调试事件记录"""
    seq: int
    timestamp: str
    source: str      # task / executor
    topic: str       # 原始 topic 名
    event: str       # 事件名称
    payload: Dict    # 事件数据
    
    def to_csv_rows(self) -> List[List[str]]:
        """转换为 CSV 行 (可能是多行)"""
        rows = []
        # 主行
        rows.append([
            self.seq, 
            self.timestamp, 
            self.source, 
            self.topic, 
            self.event,
            json.dumps(self.payload, ensure_ascii=False)[:200]  # 截断长数据
        ])
        return rows


@dataclass
class TrajectoryRecord:
    """轨迹记录 (来自 ControlROS Mock)"""
    seq: int
    timestamp: str
    arm_type: str      # LEFT / RIGHT / DUAL
    joint_count: int
    point_count: int
    duration_sec: float
    first_position: List[float]
    last_position: List[float]


# ============================================================================
# 主测试节点
# ============================================================================

class FullDataflowTester(Node):
    """
    三层联合数据流测试节点
    
    订阅所有 Debug Topics，Mock ControlROS，验证完整数据流
    """
    
    def __init__(self):
        super().__init__('full_dataflow_tester')
        
        self._callback_group = ReentrantCallbackGroup()
        
        # ============================================================
        # 输出目录
        # ============================================================
        self._output_dir = os.path.expanduser("~/g1ws/unitree_ros2/g1duarm/test_output")
        os.makedirs(self._output_dir, exist_ok=True)
        
        # ============================================================
        # 数据存储
        # ============================================================
        self._debug_events: List[DebugEvent] = []
        self._trajectory_records: List[TrajectoryRecord] = []
        self._data_lock = threading.Lock()
        
        # 计数器
        self._event_seq = 0
        self._traj_seq = 0
        
        # ============================================================
        # Task Layer Debug Subscribers
        # ============================================================
        self._task_debug_sub = self.create_subscription(
            String, '/task_debug',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug'),
            100, callback_group=self._callback_group
        )
        
        self._task_bulk_sub = self.create_subscription(
            String, '/task_debug/bulk_data',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug/bulk_data'),
            100, callback_group=self._callback_group
        )
        
        self._task_plan_goal_sub = self.create_subscription(
            String, '/task_debug/plan_motion_goal',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug/plan_motion_goal'),
            100, callback_group=self._callback_group
        )
        
        self._task_plan_result_sub = self.create_subscription(
            String, '/task_debug/plan_motion_result',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug/plan_motion_result'),
            100, callback_group=self._callback_group
        )
        
        self._task_exec_goal_sub = self.create_subscription(
            String, '/task_debug/execution_motion_goal',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug/execution_motion_goal'),
            100, callback_group=self._callback_group
        )
        
        self._task_exec_result_sub = self.create_subscription(
            String, '/task_debug/execution_motion_result',
            lambda msg: self._debug_callback(msg, 'task', '/task_debug/execution_motion_result'),
            100, callback_group=self._callback_group
        )
        
        # ============================================================
        # Executor Layer Debug Subscribers
        # ============================================================
        self._exec_init_sub = self.create_subscription(
            String, '/executor_debug/init_stage',
            lambda msg: self._debug_callback(msg, 'executor', '/executor_debug/init_stage'),
            100, callback_group=self._callback_group
        )
        
        self._exec_eval_sub = self.create_subscription(
            String, '/executor_debug/evaluate_stage',
            lambda msg: self._debug_callback(msg, 'executor', '/executor_debug/evaluate_stage'),
            100, callback_group=self._callback_group
        )
        
        self._exec_execution_sub = self.create_subscription(
            String, '/executor_debug/execution',
            lambda msg: self._debug_callback(msg, 'executor', '/executor_debug/execution'),
            100, callback_group=self._callback_group
        )
        
        # ============================================================
        # YOLO Publisher (测试输入)
        # ============================================================
        self._yolo_pub = self.create_publisher(
            YoloGraspPose,
            '/yolo_grasp_pose',
            10
        )
        self._yolo_publishing = False
        self._yolo_timer = None
        self._yolo_msg_count = 0
        
        # ============================================================
        # Mock ControlROS Action Servers
        # ============================================================
        self._left_arm_server = ActionServer(
            self, LeftArm, '/left_arm_controller/execute',
            execute_callback=self._left_arm_execute_callback,
            goal_callback=lambda _: GoalResponse.ACCEPT,
            cancel_callback=lambda _: CancelResponse.ACCEPT,
            callback_group=self._callback_group
        )
        
        self._right_arm_server = ActionServer(
            self, RightArm, '/right_arm_controller/execute',
            execute_callback=self._right_arm_execute_callback,
            goal_callback=lambda _: GoalResponse.ACCEPT,
            cancel_callback=lambda _: CancelResponse.ACCEPT,
            callback_group=self._callback_group
        )
        
        self._dual_arm_server = ActionServer(
            self, DualArm, '/dual_arm_controller/execute',
            execute_callback=self._dual_arm_execute_callback,
            goal_callback=lambda _: GoalResponse.ACCEPT,
            cancel_callback=lambda _: CancelResponse.ACCEPT,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock SetGripper Service
        # ============================================================
        self._gripper_service = self.create_service(
            SetBool, '/set_gripper',
            self._gripper_callback,
            callback_group=self._callback_group
        )
        self._gripper_count = 0
        
        # ============================================================
        # Mock ArmStates Publisher (10Hz)
        # ============================================================
        self._arm_states_pub = self.create_publisher(ArmStates, '/arm_states', 10)
        self._arm_states_timer = self.create_timer(
            0.1, self._publish_arm_states, callback_group=self._callback_group
        )
        
        # ============================================================
        # 打印启动信息
        # ============================================================
        self._print_startup_banner()
    
    def _print_startup_banner(self):
        """打印启动信息"""
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  Full Dataflow Tester - Interface → Task → Executor")
        self.get_logger().info("=" * 70)
        self.get_logger().info("")
        self.get_logger().info("Debug Topics 订阅中:")
        self.get_logger().info("  [Task]     /task_debug")
        self.get_logger().info("  [Task]     /task_debug/bulk_data")
        self.get_logger().info("  [Task]     /task_debug/plan_motion_*")
        self.get_logger().info("  [Task]     /task_debug/execution_motion_*")
        self.get_logger().info("  [Executor] /executor_debug/init_stage")
        self.get_logger().info("  [Executor] /executor_debug/evaluate_stage")
        self.get_logger().info("  [Executor] /executor_debug/execution")
        self.get_logger().info("")
        self.get_logger().info("Mock Servers 已启动:")
        self.get_logger().info("  [LeftArm]   /left_arm_controller/execute")
        self.get_logger().info("  [RightArm]  /right_arm_controller/execute")
        self.get_logger().info("  [DualArm]   /dual_arm_controller/execute")
        self.get_logger().info("  [Gripper]   /set_gripper")
        self.get_logger().info("  [ArmStates] /arm_states (10Hz)")
        self.get_logger().info("")
        self.get_logger().info("手术器械测试数据 (5个):")
        self.get_logger().info("  1. 长剪刀 (long_scissors)     - ring    - (0.35, 0.20, 0.015)")
        self.get_logger().info("  2. 短剪刀 (short_scissors)    - ring    - (0.41, 0.10, 0.015)")
        self.get_logger().info("  3. 短手术钳 (short_forceps)   - nonring - (0.31, -0.05, 0.015)")
        self.get_logger().info("  4. 平刀 (flat_knife)          - nonring - (0.22, -0.15, 0.015)")
        self.get_logger().info("  5. 镊子剪 (tweezers_scissors) - ring    - (0.26, -0.25, 0.015)")
        self.get_logger().info("=" * 70)
    

    # ============================================================
    # Debug Callback
    # ============================================================
    
    def _debug_callback(self, msg: String, source: str, topic: str):
        """处理 Debug 消息"""
        self._event_seq += 1
        
        try:
            data = json.loads(msg.data)
            event_name = data.get('event', 'unknown')
            payload = data.get('data', data)  # 如果没有 'data' 字段，用整个 data
            timestamp = data.get('timestamp', datetime.now().isoformat())
            
            event = DebugEvent(
                seq=self._event_seq,
                timestamp=timestamp,
                source=source,
                topic=topic,
                event=event_name,
                payload=payload
            )
            
            with self._data_lock:
                self._debug_events.append(event)
            
            # 简短日志
            topic_short = topic.split('/')[-1]
            self.get_logger().info(
                f"[{source.upper():8}] #{self._event_seq:4d} {topic_short}: {event_name}"
            )
            
        except json.JSONDecodeError as e:
            self.get_logger().error(f"JSON parse error on {topic}: {e}")
    
    # ============================================================
    # Mock ControlROS Callbacks
    # ============================================================
    
    def _left_arm_execute_callback(self, goal_handle):
        """Mock LeftArm 执行"""
        return self._arm_execute_common(goal_handle, 'LEFT', LeftArm)
    
    def _right_arm_execute_callback(self, goal_handle):
        """Mock RightArm 执行"""
        return self._arm_execute_common(goal_handle, 'RIGHT', RightArm)
    
    def _dual_arm_execute_callback(self, goal_handle):
        """Mock DualArm 执行"""
        return self._arm_execute_common(goal_handle, 'DUAL', DualArm)
    
    def _arm_execute_common(self, goal_handle, arm_type: str, action_type):
        """通用 Arm 执行处理"""
        self._traj_seq += 1
        
        goal = goal_handle.request
        traj = goal.trajectory
        
        joint_count = len(traj.joint_names) if traj.joint_names else 0
        point_count = len(traj.points) if traj.points else 0
        
        # 计算轨迹时长
        duration = 0.0
        first_pos = []
        last_pos = []
        
        if point_count > 0:
            last_point = traj.points[-1]
            duration = last_point.time_from_start.sec + last_point.time_from_start.nanosec * 1e-9
            first_pos = list(traj.points[0].positions) if traj.points[0].positions else []
            last_pos = list(last_point.positions) if last_point.positions else []
        
        # 记录轨迹
        record = TrajectoryRecord(
            seq=self._traj_seq,
            timestamp=datetime.now().isoformat(),
            arm_type=arm_type,
            joint_count=joint_count,
            point_count=point_count,
            duration_sec=duration,
            first_position=first_pos[:7] if first_pos else [],  # 只取前7个
            last_position=last_pos[:7] if last_pos else []
        )
        
        with self._data_lock:
            self._trajectory_records.append(record)
        
        self.get_logger().info(
            f"[TRAJ] {arm_type:5} #{self._traj_seq} | joints={joint_count}, "
            f"points={point_count}, duration={duration:.2f}s"
        )
        
        # 模拟执行时间 (快速模式)
        time.sleep(min(duration * 0.1, 0.5))  # 最多等待 0.5s
        
        goal_handle.succeed()
        
        result = action_type.Result()
        result.success = True
        return result
    
    def _gripper_callback(self, request, response):
        """Mock 夹爪服务"""
        self._gripper_count += 1
        cmd = "OPEN" if request.data else "CLOSE"
        self.get_logger().info(f"[GRIPPER] #{self._gripper_count} {cmd}")
        
        response.success = True
        response.message = f"Gripper {cmd} success"
        return response
    
    def _publish_arm_states(self):
        """发布 Mock ArmStates"""
        msg = ArmStates()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = 'torso_link'
        
        # 左臂状态
        msg.left = ArmStatus()
        msg.left.mode = 'READY'
        msg.left.gripper_state = True  # 开启
        
        # 右臂状态
        msg.right = ArmStatus()
        msg.right.mode = 'READY'
        msg.right.gripper_state = True
        
        self._arm_states_pub.publish(msg)
    
    # ============================================================
    # YOLO 发布
    # ============================================================
    
    def publish_yolo_data(self):
        """发布 5 个手术器械的 YoloGraspPose"""
        self._yolo_msg_count += 1
        
        # 手术器械定义: (name, type, position, confidence)
        surgical_instruments = [
            ("long_scissors",    "ring",    (0.35, 0.20,  0.015), 0.92),
            ("short_scissors",   "ring",    (0.41, 0.10,  0.015), 0.89),
            ("short_forceps",    "nonring", (0.31, -0.05, 0.015), 0.95),
            ("flat_knife",       "nonring", (0.22, -0.15, 0.015), 0.88),
            ("tweezers_scissors","ring",    (0.26, -0.25, 0.015), 0.91),
        ]
        
        for i, (name, obj_type, pos, conf) in enumerate(surgical_instruments):
            msg = YoloGraspPose()
            msg.object_id = i
            msg.name = name
            msg.type = obj_type
            
            msg.pose_stamped = PoseStamped()
            msg.pose_stamped.header = Header()
            msg.pose_stamped.header.stamp = self.get_clock().now().to_msg()
            msg.pose_stamped.header.frame_id = 'torso_link'
            msg.pose_stamped.pose = Pose()
            msg.pose_stamped.pose.position = Point(x=pos[0], y=pos[1], z=pos[2])
            msg.pose_stamped.pose.orientation = Quaternion(w=1.0, x=0.0, y=0.0, z=0.0)
            
            msg.confidence = conf
            
            self._yolo_pub.publish(msg)
        
        if self._yolo_msg_count % 5 == 0:
            self.get_logger().info(f"[YOLO] Published batch #{self._yolo_msg_count // 5} (5 objects)")
    
    def start_yolo_publishing(self):
        """启动 YOLO 周期发布"""
        if self._yolo_publishing:
            self.get_logger().warn("YOLO publishing already started!")
            return
        
        self.get_logger().info("")
        self.get_logger().info("-" * 50)
        self.get_logger().info("  YOLO 数据发布已启动 (1Hz)")
        self.get_logger().info("  请在 Interface 终端输入:")
        self.get_logger().info("    mode: AUTO")
        self.get_logger().info("    armNum: 1 (单臂) 或 2 (双臂)")
        self.get_logger().info("    task: GRASP_PLACE")
        self.get_logger().info("-" * 50)
        
        self._yolo_timer = self.create_timer(1.0, self.publish_yolo_data)
        self._yolo_publishing = True
    
    def stop_yolo_publishing(self):
        """停止 YOLO 发布"""
        if not self._yolo_publishing:
            return
        
        if self._yolo_timer:
            self._yolo_timer.cancel()
            self._yolo_timer = None
        
        self._yolo_publishing = False
        self.get_logger().info("  YOLO 发布已停止")
    
    # ============================================================
    # 数据导出
    # ============================================================
    
    def export_csv(self) -> str:
        """导出完整数据流 CSV"""
        timestamp_str = datetime.now().strftime("%Y%m%d_%H%M%S")
        
        # 导出 Debug 事件
        debug_file = os.path.join(self._output_dir, f"dataflow_debug_{timestamp_str}.csv")
        with self._data_lock:
            with open(debug_file, 'w', newline='', encoding='utf-8') as f:
                writer = csv.writer(f)
                writer.writerow(['seq', 'timestamp', 'source', 'topic', 'event', 'payload'])
                
                for event in self._debug_events:
                    for row in event.to_csv_rows():
                        writer.writerow(row)
        
        # 导出轨迹记录
        traj_file = os.path.join(self._output_dir, f"dataflow_traj_{timestamp_str}.csv")
        with self._data_lock:
            with open(traj_file, 'w', newline='', encoding='utf-8') as f:
                writer = csv.writer(f)
                writer.writerow(['seq', 'timestamp', 'arm_type', 'joint_count', 'point_count', 
                               'duration_sec', 'first_position', 'last_position'])
                
                for rec in self._trajectory_records:
                    writer.writerow([
                        rec.seq, rec.timestamp, rec.arm_type, rec.joint_count, rec.point_count,
                        f"{rec.duration_sec:.3f}",
                        str(rec.first_position),
                        str(rec.last_position)
                    ])
        
        self.get_logger().info(f"")
        self.get_logger().info(f"CSV 已导出:")
        self.get_logger().info(f"  Debug: {debug_file}")
        self.get_logger().info(f"  Traj:  {traj_file}")
        
        return debug_file
    
    def print_statistics(self):
        """打印统计信息"""
        with self._data_lock:
            total_events = len(self._debug_events)
            task_events = sum(1 for e in self._debug_events if e.source == 'task')
            exec_events = sum(1 for e in self._debug_events if e.source == 'executor')
            total_traj = len(self._trajectory_records)
        
        print("")
        print("=" * 50)
        print("  统计信息")
        print("=" * 50)
        print(f"  Debug 事件总数: {total_events}")
        print(f"    - Task Layer:     {task_events}")
        print(f"    - Executor Layer: {exec_events}")
        print(f"  轨迹记录总数:   {total_traj}")
        print(f"  夹爪指令次数:   {self._gripper_count}")
        print(f"  YOLO 发布批次:  {self._yolo_msg_count // 5}")
        print("=" * 50)
    
    def print_last_events(self, n: int = 10):
        """打印最近 n 个事件"""
        with self._data_lock:
            events = self._debug_events[-n:] if len(self._debug_events) >= n else self._debug_events
        
        print("")
        print(f"最近 {len(events)} 个 Debug 事件:")
        print("-" * 70)
        for e in events:
            topic_short = e.topic.split('/')[-1]
            print(f"  #{e.seq:4d} [{e.source:8}] {topic_short:25} | {e.event}")
        print("-" * 70)
    
    def reset_data(self):
        """重置所有数据"""
        with self._data_lock:
            self._debug_events.clear()
            self._trajectory_records.clear()
            self._event_seq = 0
            self._traj_seq = 0
            self._gripper_count = 0
            self._yolo_msg_count = 0
        
        self.get_logger().info("  所有数据已重置")


# ============================================================================
# Main
# ============================================================================

def main(args=None):
    rclpy.init(args=args)
    
    tester = FullDataflowTester()
    
    executor = MultiThreadedExecutor(num_threads=6)
    executor.add_node(tester)
    
    spin_thread = threading.Thread(target=executor.spin, daemon=True)
    spin_thread.start()
    
    try:
        time.sleep(1.0)  # 等待初始化
        
        # 打印命令菜单
        print("")
        print("=" * 50)
        print("  命令:")
        print("=" * 50)
        print("  [P] Start YOLO publishing (1Hz)")
        print("  [S] Stop YOLO publishing")
        print("  [C] Export CSV report")
        print("  [T] Print statistics")
        print("  [D] Print last 10 debug events")
        print("  [R] Reset all data")
        print("  [Q] Quit")
        print("=" * 50)
        
        while rclpy.ok():
            try:
                user_input = input("\n输入命令 [P/S/C/T/D/R/Q]: ").strip().upper()
                
                if user_input == 'Q':
                    print("退出测试...")
                    tester.stop_yolo_publishing()
                    break
                    
                elif user_input == 'P':
                    tester.start_yolo_publishing()
                    
                elif user_input == 'S':
                    tester.stop_yolo_publishing()
                    
                elif user_input == 'C':
                    tester.export_csv()
                    
                elif user_input == 'T':
                    tester.print_statistics()
                    
                elif user_input == 'D':
                    tester.print_last_events(10)
                    
                elif user_input == 'R':
                    tester.reset_data()
                    
                else:
                    print(f"  未知命令: {user_input}")
                    
            except EOFError:
                break
        
    except KeyboardInterrupt:
        print("\n中断...")
    finally:
        tester.stop_yolo_publishing()
        executor.shutdown()
        tester.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
