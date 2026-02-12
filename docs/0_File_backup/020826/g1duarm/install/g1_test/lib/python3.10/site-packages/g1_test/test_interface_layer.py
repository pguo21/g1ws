#!/usr/bin/env python3
"""
test_interface_layer.py
=======================

Interface Layer 数据流测试节点

功能:
1. [AUTO 模式] 发布 5 个手术器械的 YoloGraspPose
2. 作为 Mock Action Server 拦截 StrategyTask.Goal
3. 验证 Goal 中的 grasp_targets[] 和 place_targets[] 数据
4. 发送 Feedback 和 Result 回 Interface

测试流程:
┌────────────────────────────────────────────────────────────────────┐
│  Test Node (本文件)                    │  Interface Node (用户操作)  │
├────────────────────────────────────────────────────────────────────┤
│  1. 启动 Mock Action Server           │                             │
│  2. [可选] 发布 5 个 YoloGraspPose    │                             │
│                                        │  用户输入: AUTO/MANUAL      │
│                                        │  用户输入: armNum (1/2)     │
│                                        │  用户输入: task_Type        │
│  3. 拦截 Goal, 打印并验证数据         │                             │
│  4. 发送 Feedback (每个物体一次)       │  Interface 接收 Feedback    │
│  5. 发送 Result                        │  Interface 接收 Result      │
└────────────────────────────────────────────────────────────────────┘

手术器械 (AUTO 模式):
  - 长剪刀 (long_scissors)     - type: ring
  - 短剪刀 (short_scissors)    - type: ring  
  - 短手术钳 (short_forceps)   - type: nonring
  - 平刀 (flat_knife)          - type: nonring
  - 镊子剪 (tweezers_scissors) - type: ring

用法:
  # Terminal 1: 启动测试节点
  ros2 run g1_test test_interface_layer
  
  # Terminal 2: 启动 Interface 节点
  ros2 run g1_strategy g1_strategy_interface
  
  # 在 Interface 终端:
  #   - 输入模式: AUTO 或 MANUAL
  #   - 输入 armNum: 1 或 2
  #   - 输入 task_Type: GRASP / PLACE / GRASP_PLACE 等
  #   - [MANUAL 模式] 手动输入 grasp points
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, GoalResponse, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

import time
import sys
import threading
from typing import List, Optional

from std_msgs.msg import Header
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion

# g1_interfaces
from g1_interfaces.msg import (
    YoloGraspPose,
    GraspTarget, PlaceTarget,
    ObjectInfo, ObjectClass,
    ActionInfo, ActionComp, TaskStatus
)
from g1_interfaces.action import StrategyTask


class InterfaceLayerDataFlowTester(Node):
    """
    Interface Layer 数据流测试节点
    
    功能:
    1. 发布模拟 YOLO 数据
    2. 作为 Mock Action Server 拦截 Goal
    3. 验证数据流正确性
    """
    
    def __init__(self):
        super().__init__('interface_layer_dataflow_tester')
        
        self._callback_group = ReentrantCallbackGroup()
        
        # ============================================================
        # YOLO Publisher (模拟输入)
        # ============================================================
        self._yolo_pub = self.create_publisher(
            YoloGraspPose,
            '/yolo_grasp_pose',
            10
        )
        
        # ============================================================
        # Mock StrategyTask Action Server (拦截 Goal)
        # ============================================================
        self._action_server = ActionServer(
            self,
            StrategyTask,
            '/strategy_task_action',
            execute_callback=self._execute_callback,
            goal_callback=self._goal_callback,
            cancel_callback=self._cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # 测试状态
        # ============================================================
        self._received_goal: Optional[StrategyTask.Goal] = None
        self._goal_received_event = threading.Event()
        self._test_results: List[dict] = []
        
        # YOLO 发布状态
        self._yolo_publishing = False
        self._yolo_timer = None
        
        self.get_logger().info("=" * 70)
        self.get_logger().info("  Interface Layer DataFlow Tester")
        self.get_logger().info("=" * 70)
        self.get_logger().info("")
        self.get_logger().info("Mock Action Server 已启动，等待 Interface 发送 Goal...")
        self.get_logger().info("")
        self.get_logger().info("测试物体 (手术器械) - AUTO 模式时发布:")
        self.get_logger().info("  1. 长剪刀 (long_scissors)     - type: ring")
        self.get_logger().info("  2. 短剪刀 (short_scissors)    - type: ring")
        self.get_logger().info("  3. 短手术钳 (short_forceps)   - type: nonring")
        self.get_logger().info("  4. 平刀 (flat_knife)          - type: nonring")
        self.get_logger().info("  5. 镊子剪 (tweezers_scissors) - type: ring")
        self.get_logger().info("")
        self.get_logger().info("预期放置点分配 (来自 placeSpots.yaml):")
        self.get_logger().info("  ring    -> default_place_1 (0.20, 0.10, -0.80)")
        self.get_logger().info("  nonring -> default_place_2 (0.20, 0.10, 0.80)")
        self.get_logger().info("=" * 70)
    
    # ============================================================
    # Action Server Callbacks
    # ============================================================
    
    def _goal_callback(self, goal_request):
        """Goal 接收回调 - 在这里拦截并验证 Goal"""
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  [GOAL RECEIVED] StrategyTask.Goal intercepted!")
        self.get_logger().info("=" * 70)
        
        # 保存 Goal
        self._received_goal = goal_request
        
        # ============================================================
        # 打印完整 Goal 内容
        # ============================================================
        self._print_goal_contents(goal_request)
        
        # 验证数据
        self._verify_goal_data(goal_request)
        
        # 触发事件
        self._goal_received_event.set()
        
        return GoalResponse.ACCEPT
    
    def _cancel_callback(self, goal_handle):
        """取消回调"""
        return CancelResponse.ACCEPT
    
    async def _execute_callback(self, goal_handle):
        """
        执行回调 - 发送 Feedback 和 Result
        """
        self.get_logger().info("")
        self.get_logger().info("-" * 70)
        self.get_logger().info("  [EXECUTE] Sending mock Feedback and Result...")
        self.get_logger().info("-" * 70)
        
        goal = goal_handle.request
        
        # ============================================================
        # 发送多个 Feedback (模拟执行过程)
        # ============================================================
        total_objects = len(goal.grasp_targets)
        if total_objects == 0:
            total_objects = 1  # 至少发送一个 feedback
        
        for i in range(total_objects):
            feedback = StrategyTask.Feedback()
            
            # header
            feedback.header = Header()
            feedback.header.stamp = self.get_clock().now().to_msg()
            feedback.header.frame_id = 'torso_link'
            
            # action_INFO
            feedback.action_info = ActionInfo()
            feedback.action_info.scene_id = goal.scene_id
            feedback.action_info.stage_id = i + 1
            feedback.action_info.op_id = 1
            
            # action_COMP
            feedback.action_comp = ActionComp()
            feedback.action_comp.type = "GRASP"
            feedback.action_comp.stage = "executing"
            feedback.action_comp.arm = "LEFT" if i % 2 == 0 else "RIGHT"
            
            # task_Module
            feedback.task_module = "grasp_module"
            
            # task_Status
            feedback.task_status = TaskStatus()
            feedback.task_status.process_time = float(i * 2.5)
            feedback.task_status.object_completed = i + 1
            feedback.task_status.objects_total = total_objects
            feedback.task_status.status_msg = f"Processing object {i + 1}/{total_objects}"
            
            # 打印 Feedback
            self.get_logger().info(f"")
            self.get_logger().info(f"  [FEEDBACK {i+1}/{total_objects}]")
            self.get_logger().info(f"    action_INFO.scene_id: {feedback.action_info.scene_id}")
            self.get_logger().info(f"    action_INFO.stage_id: {feedback.action_info.stage_id}")
            self.get_logger().info(f"    action_INFO.op_id: {feedback.action_info.op_id}")
            self.get_logger().info(f"    action_COMP.type: {feedback.action_comp.type}")
            self.get_logger().info(f"    action_COMP.stage: {feedback.action_comp.stage}")
            self.get_logger().info(f"    action_COMP.arm: {feedback.action_comp.arm}")
            self.get_logger().info(f"    task_Module: {feedback.task_module}")
            self.get_logger().info(f"    task_Status.object_completed: {feedback.task_status.object_completed}")
            self.get_logger().info(f"    task_Status.objects_total: {feedback.task_status.objects_total}")
            self.get_logger().info(f"    task_Status.status_msg: {feedback.task_status.status_msg}")
            
            goal_handle.publish_feedback(feedback)
            time.sleep(0.5)  # 模拟处理时间
        
        # ============================================================
        # 发送 Result
        # ============================================================
        result = StrategyTask.Result()
        
        # header
        result.header = Header()
        result.header.stamp = self.get_clock().now().to_msg()
        result.header.frame_id = 'torso_link'
        
        # action_INFO
        result.action_info = ActionInfo()
        result.action_info.scene_id = goal.scene_id
        result.action_info.stage_id = total_objects
        result.action_info.op_id = 1
        
        # action_COMP
        result.action_comp = ActionComp()
        result.action_comp.type = "COMPLETE"
        result.action_comp.stage = "done"
        result.action_comp.arm = "BOTH"
        
        # task_Module
        result.task_module = "task_completed"
        
        # task_Status
        result.task_status = TaskStatus()
        result.task_status.process_time = float(total_objects * 2.5)
        result.task_status.object_completed = total_objects
        result.task_status.objects_total = total_objects
        result.task_status.status_msg = "All objects processed successfully"
        
        # 打印 Result
        self.get_logger().info(f"")
        self.get_logger().info(f"  [RESULT]")
        self.get_logger().info(f"    action_INFO.scene_id: {result.action_info.scene_id}")
        self.get_logger().info(f"    action_INFO.stage_id: {result.action_info.stage_id}")
        self.get_logger().info(f"    action_COMP.type: {result.action_comp.type}")
        self.get_logger().info(f"    action_COMP.stage: {result.action_comp.stage}")
        self.get_logger().info(f"    task_Module: {result.task_module}")
        self.get_logger().info(f"    task_Status.status_msg: {result.task_status.status_msg}")
        
        goal_handle.succeed()
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  [TEST COMPLETE] Check Interface node for output")
        self.get_logger().info("=" * 70)
        
        return result
    
    # ============================================================
    # 数据验证
    # ============================================================
    
    def _print_goal_contents(self, goal):
        """打印完整的 Goal 内容"""
        self.get_logger().info("")
        self.get_logger().info("  [GOAL CONTENTS]")
        self.get_logger().info(f"    header.frame_id: {goal.header.frame_id}")
        self.get_logger().info(f"    scene_id: {goal.scene_id}")
        self.get_logger().info(f"    task_type: {goal.task_type}")
        self.get_logger().info(f"    arm_num: {goal.arm_num}")
        self.get_logger().info("")
        
        # ============================================================
        # 打印 grasp_targets[]
        # ============================================================
        self.get_logger().info(f"  [GRASP_TARGETS] count: {len(goal.grasp_targets)}")
        for i, target in enumerate(goal.grasp_targets):
            self.get_logger().info(f"    --- grasp_target[{i}] ---")
            self.get_logger().info(f"      object_info.object_id: {target.object_info.object_id}")
            self.get_logger().info(f"      object_info.object_class.name: {target.object_info.object_class.name}")
            self.get_logger().info(f"      object_info.object_class.type: {target.object_info.object_class.type}")
            
            pose = target.grasp_pose.grasp_pose_stamped.pose
            self.get_logger().info(f"      grasp_pose.position: ({pose.position.x:.3f}, {pose.position.y:.3f}, {pose.position.z:.3f})")
            self.get_logger().info(f"      grasp_pose.orientation: ({pose.orientation.x:.3f}, {pose.orientation.y:.3f}, {pose.orientation.z:.3f}, {pose.orientation.w:.3f})")
            
            if hasattr(target.grasp_pose, 'grasp_comp'):
                self.get_logger().info(f"      grasp_comp.confidence: {target.grasp_pose.grasp_comp.confidence:.3f}")
        
        self.get_logger().info("")
        
        # ============================================================
        # 打印 place_targets[]
        # ============================================================
        self.get_logger().info(f"  [PLACE_TARGETS] count: {len(goal.place_targets)}")
        for i, target in enumerate(goal.place_targets):
            self.get_logger().info(f"    --- place_target[{i}] ---")
            self.get_logger().info(f"      object_info.object_id: {target.object_info.object_id}")
            self.get_logger().info(f"      object_info.object_class.name: {target.object_info.object_class.name}")
            self.get_logger().info(f"      object_info.object_class.type: {target.object_info.object_class.type}")
            
            pose = target.place_pose.place_pose_stamped.pose
            self.get_logger().info(f"      place_pose.position: ({pose.position.x:.3f}, {pose.position.y:.3f}, {pose.position.z:.3f})")
            self.get_logger().info(f"      place_pose.orientation: ({pose.orientation.x:.3f}, {pose.orientation.y:.3f}, {pose.orientation.z:.3f}, {pose.orientation.w:.3f})")
    
    def _verify_goal_data(self, goal):
        """验证 Goal 数据正确性"""
        self.get_logger().info("")
        self.get_logger().info("  [DATA VERIFICATION]")
        
        errors = []
        warnings = []
        
        # 1. 检查 scene_id
        if goal.scene_id <= 0:
            warnings.append(f"scene_id={goal.scene_id} (expected > 0)")
        else:
            self.get_logger().info(f"    ✓ scene_id: {goal.scene_id}")
        
        # 2. 检查 task_type
        valid_task_types = ['GRASP', 'PLACE', 'GRASP_PLACE', 'PICK_PLACE']
        if goal.task_type not in valid_task_types:
            warnings.append(f"task_type='{goal.task_type}' (expected one of {valid_task_types})")
        else:
            self.get_logger().info(f"    ✓ task_type: {goal.task_type}")
        
        # 3. 检查 arm_num
        valid_arm_nums = ['ONE', 'TWO', '1', '2']
        if goal.arm_num not in valid_arm_nums:
            warnings.append(f"arm_num='{goal.arm_num}' (expected one of {valid_arm_nums})")
        else:
            self.get_logger().info(f"    ✓ arm_num: {goal.arm_num}")
        
        # 4. 检查 grasp_targets (应该有 5 个)
        if len(goal.grasp_targets) == 0:
            errors.append("grasp_targets is empty (expected 5)")
        elif len(goal.grasp_targets) != 5:
            warnings.append(f"grasp_targets count={len(goal.grasp_targets)} (expected 5)")
        else:
            self.get_logger().info(f"    ✓ grasp_targets count: {len(goal.grasp_targets)}")
            
            # 统计 ring/nonring
            ring_count = 0
            nonring_count = 0
            for target in goal.grasp_targets:
                obj_type = target.object_info.object_class.type
                if obj_type == "ring":
                    ring_count += 1
                elif obj_type == "nonring":
                    nonring_count += 1
            
            if ring_count == 3 and nonring_count == 2:
                self.get_logger().info(f"    ✓ 类型分布正确: ring={ring_count}, nonring={nonring_count}")
            else:
                warnings.append(f"类型分布: ring={ring_count}, nonring={nonring_count} (expected ring=3, nonring=2)")
        
        # 5. 检查 place_targets (应该根据 type 分配)
        if 'PLACE' in goal.task_type.upper():
            if len(goal.place_targets) == 0:
                errors.append(f"place_targets is empty for task_type={goal.task_type}")
            else:
                self.get_logger().info(f"    ✓ place_targets count: {len(goal.place_targets)}")
                
                # 验证放置点分配是否正确
                self.get_logger().info("")
                self.get_logger().info("  [PLACE TARGET ASSIGNMENT VERIFICATION]")
                
                for i, place_target in enumerate(goal.place_targets):
                    obj_type = place_target.object_info.object_class.type
                    place_pos = place_target.place_pose.place_pose_stamped.pose.position
                    
                    # 预期: ring -> (0.20, 0.10, -0.80), nonring -> (0.20, 0.10, 0.80)
                    if obj_type == "ring":
                        expected_z = -0.80
                        expected_name = "default_place_1"
                    else:  # nonring
                        expected_z = 0.80
                        expected_name = "default_place_2"
                    
                    # 检查 z 坐标是否匹配
                    if abs(place_pos.z - expected_z) < 0.01:
                        self.get_logger().info(
                            f"    ✓ place_target[{i}]: type={obj_type} -> "
                            f"z={place_pos.z:.2f} (correct: {expected_name})"
                        )
                    else:
                        warnings.append(
                            f"place_target[{i}]: type={obj_type}, z={place_pos.z:.2f} "
                            f"(expected z={expected_z} for {expected_name})"
                        )
        
        # 打印结果
        self.get_logger().info("")
        if errors:
            self.get_logger().error(f"    ERRORS ({len(errors)}):")
            for e in errors:
                self.get_logger().error(f"      ✗ {e}")
        
        if warnings:
            self.get_logger().warn(f"    WARNINGS ({len(warnings)}):")
            for w in warnings:
                self.get_logger().warn(f"      ⚠ {w}")
        
        if not errors and not warnings:
            self.get_logger().info("    ✓ All data verified successfully!")
        
        self._test_results.append({
            'errors': errors,
            'warnings': warnings,
            'grasp_count': len(goal.grasp_targets),
            'place_count': len(goal.place_targets)
        })
    
    # ============================================================
    # 测试执行
    # ============================================================
    
    def publish_yolo_data(self):
        """
        周期性发布 5 个手术器械的 YoloGraspPose
        
        物体定义:
          - 长剪刀 (long_scissors)     - type: ring
          - 短剪刀 (short_scissors)    - type: ring  
          - 短手术钳 (short_forceps)   - type: nonring
          - 平刀 (flat_knife)          - type: nonring
          - 镊子剪 (tweezers_scissors) - type: ring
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
        
        # 逐个发布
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
    
    def start_yolo_publishing(self):
        """启动周期性 YOLO 数据发布 (1Hz)"""
        if self._yolo_publishing:
            self.get_logger().warn("YOLO publishing already started!")
            return
        
        self.get_logger().info("")
        self.get_logger().info("-" * 70)
        self.get_logger().info("  启动周期性 YOLO 数据发布 (1Hz)...")
        self.get_logger().info("-" * 70)
        
        # 手术器械定义
        surgical_instruments = [
            ("long_scissors",    "ring",    (0.35, 0.20,  0.05), 0.92),
            ("short_scissors",   "ring",    (0.40, 0.10,  0.03), 0.89),
            ("short_forceps",    "nonring", (0.38, -0.05, 0.04), 0.95),
            ("flat_knife",       "nonring", (0.42, -0.15, 0.02), 0.88),
            ("tweezers_scissors","ring",    (0.36, -0.25, 0.06), 0.91),
        ]
        
        for i, (name, obj_type, _, _) in enumerate(surgical_instruments):
            type_marker = "[RING]" if obj_type == "ring" else "[NONR]"
            self.get_logger().info(f"    [{i+1}/5] {type_marker} {name}")
        
        ring_count = sum(1 for _, t, _, _ in surgical_instruments if t == "ring")
        nonring_count = len(surgical_instruments) - ring_count
        self.get_logger().info(f"  统计: ring={ring_count}, nonring={nonring_count}")
        self.get_logger().info("")
        
        # 创建定时器 (1Hz = 1秒)
        self._yolo_timer = self.create_timer(1.0, self.publish_yolo_data)
        self._yolo_publishing = True
        
        self.get_logger().info("  YOLO 数据发布已启动! (按 'S' 停止)")
    
    def stop_yolo_publishing(self):
        """停止 YOLO 数据发布"""
        if not self._yolo_publishing:
            self.get_logger().warn("YOLO publishing not started!")
            return
        
        if self._yolo_timer:
            self._yolo_timer.cancel()
            self._yolo_timer = None
        
        self._yolo_publishing = False
        self.get_logger().info("  YOLO 数据发布已停止")
    
    def wait_for_goal(self, timeout: float = 60.0) -> bool:
        """等待 Goal 到达"""
        return self._goal_received_event.wait(timeout=timeout)


def main(args=None):
    rclpy.init(args=args)
    
    tester = InterfaceLayerDataFlowTester()
    
    # 使用多线程执行器
    executor = MultiThreadedExecutor(num_threads=4)
    executor.add_node(tester)
    
    # 启动 executor 线程
    spin_thread = threading.Thread(target=executor.spin, daemon=True)
    spin_thread.start()
    
    try:
        # 等待初始化
        time.sleep(1.0)
        
        # 用户交互菜单
        print("")
        print("=" * 70)
        print("  测试节点命令:")
        print("=" * 70)
        print("  [P] 启动周期性 YOLO 发布 (1Hz) - 用于 AUTO 模式测试")
        print("  [S] 停止 YOLO 发布")
        print("  [W] 仅等待 Goal (用于 MANUAL 模式测试)")
        print("  [Q] 退出")
        print("=" * 70)
        print("")
        print("  请在另一终端启动: ros2 run g1_strategy g1_strategy_interface")
        print("  然后在 Interface 终端按提示输入 mode, armNum, task_Type")
        print("=" * 70)
        
        while rclpy.ok():
            try:
                user_input = input("\n输入命令 [P/S/W/Q]: ").strip().upper()
                
                if user_input == 'Q':
                    print("退出测试...")
                    tester.stop_yolo_publishing()
                    break
                    
                elif user_input == 'P':
                    # 启动周期性 YOLO 发布并等待 Goal
                    tester.start_yolo_publishing()
                    print("")
                    print("-" * 70)
                    print("  YOLO 数据正在以 1Hz 持续发布")
                    print("  现在请在 Interface 终端:")
                    print("    1. 输入模式: AUTO")
                    print("    2. 输入 armNum: 1 或 2")
                    print("    3. 输入 task_Type: GRASP_PLACE 等")
                    print("-" * 70)
                    
                    # 等待 Goal
                    print("  等待 Interface 发送 Goal...")
                    if tester.wait_for_goal(timeout=120.0):
                        print("  Goal 已接收! 正在处理...")
                        time.sleep(6.0)  # 等待 Feedback/Result 完成
                        print("  测试完成!")
                        # 重置事件以便下次测试
                        tester._goal_received_event.clear()
                        tester._received_goal = None
                    else:
                        print("  [TIMEOUT] 未收到 Goal")
                
                elif user_input == 'S':
                    # 停止 YOLO 发布
                    tester.stop_yolo_publishing()
                        
                elif user_input == 'W':
                    # 仅等待 Goal (MANUAL 模式)
                    print("")
                    print("-" * 70)
                    print("  等待模式 (MANUAL 测试)")
                    print("  请在 Interface 终端:")
                    print("    1. 输入模式: MANUAL")
                    print("    2. 手动输入 grasp points")
                    print("    3. 输入 armNum 和 task_Type")
                    print("-" * 70)
                    print("  等待 Interface 发送 Goal...")
                    
                    if tester.wait_for_goal(timeout=180.0):
                        print("  Goal 已接收! 正在处理...")
                        time.sleep(6.0)
                        print("  测试完成!")
                        tester._goal_received_event.clear()
                        tester._received_goal = None
                    else:
                        print("  [TIMEOUT] 未收到 Goal")
                        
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
