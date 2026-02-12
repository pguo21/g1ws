#!/usr/bin/env python3
"""
test_task_layer.py
==================

Task Layer 数据流测试节点

功能:
1. 订阅 /task_debug Topic (接收 Task Layer 内部数据)
2. 发布 5 个手术器械的 YoloGraspPose
3. Mock Executor 拦截 PlanMotion / ExecutionMotion Action
4. Mock Back2GPState Service
5. Mock ArmStates Publisher
6. **输出 CSV 文件**供审阅

输出文件:
- task_debug_YYYYMMDD_HHMMSS.csv - 包含所有 Debug 事件的详细数据

手术器械:
  - 长剪刀 (long_scissors)     - type: ring
  - 短剪刀 (short_scissors)    - type: ring  
  - 短手术钳 (short_forceps)   - type: nonring
  - 平刀 (flat_knife)          - type: nonring
  - 镊子剪 (tweezers_scissors) - type: ring

用法:
  # Terminal 1: 启动测试节点
  ros2 run g1_test test_task_layer
  
  # Terminal 2: 启动 Interface 节点 (真实)
  ros2 run g1_strategy g1_strategy_interface
  
  # Terminal 3: 启动 Task 节点 (真实)
  ros2 run g1_strategy g1_strategy_task

命令:
  [P] Start YOLO publishing (1Hz)
  [S] Stop YOLO publishing
  [C] Export CSV file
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
from typing import List, Optional, Dict, Any
from collections import OrderedDict

from std_msgs.msg import Header, String
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion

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
    ExecuteMsg, ExecuteStatus, TrajInfo, TrajComp, IKJointsComp
)
from g1_interfaces.action import PlanMotion, ExecutionMotion
from g1_interfaces.srv import Back2GPState


class TaskLayerDataFlowTester(Node):
    """
    Task Layer 数据流测试节点
    
    订阅 /task_debug Topic，收集所有 Debug 数据，并输出 CSV 文件
    """
    
    def __init__(self):
        super().__init__('task_layer_dataflow_tester')
        
        self._callback_group = ReentrantCallbackGroup()
        
        # ============================================================
        # Task Debug Subscriber (接收 Task Layer 内部数据)
        # ============================================================
        self._debug_sub = self.create_subscription(
            String,
            '/task_debug',
            self._task_debug_callback,
            100,
            callback_group=self._callback_group
        )
        
        # 存储收到的所有 Debug 数据 (按顺序)
        self._debug_events: List[Dict] = []
        self._debug_data_lock = threading.Lock()
        
        # CSV 输出目录
        self._output_dir = os.path.expanduser("~/g1ws/unitree_ros2/g1duarm/test_output")
        os.makedirs(self._output_dir, exist_ok=True)
        
        # ============================================================
        # YOLO Publisher (模拟输入)
        # ============================================================
        self._yolo_pub = self.create_publisher(
            YoloGraspPose,
            '/yolo_grasp_pose',
            10
        )
        
        # ============================================================
        # Mock PlanMotion Action Server
        # ============================================================
        self._plan_motion_server = ActionServer(
            self,
            PlanMotion,
            '/plan_motion_action',
            execute_callback=self._plan_motion_execute_callback,
            goal_callback=self._plan_motion_goal_callback,
            cancel_callback=self._plan_motion_cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock ExecutionMotion Action Server
        # ============================================================
        self._execution_motion_server = ActionServer(
            self,
            ExecutionMotion,
            '/execution_motion_action',
            execute_callback=self._execution_motion_execute_callback,
            goal_callback=self._execution_motion_goal_callback,
            cancel_callback=self._execution_motion_cancel_callback,
            callback_group=self._callback_group
        )
        
        # ============================================================
        # Mock Back2GPState Service
        # ============================================================
        self._back_to_gp_service = self.create_service(
            Back2GPState,
            '/back_to_gp_state',
            self._back_to_gp_callback,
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
        # 测试状态
        # ============================================================
        self._plan_motion_count = 0
        self._execution_motion_count = 0
        self._back_to_gp_count = 0
        self._debug_msg_count = 0
        
        # YOLO 发布状态
        self._yolo_publishing = False
        self._yolo_timer = None
        self._yolo_msg_count = 0
        
        # 存储收到的数据
        self._received_plan_goals: List[PlanMotion.Goal] = []
        self._received_exec_goals: List[ExecutionMotion.Goal] = []
        
        self._print_startup_banner()
    
    def _print_startup_banner(self):
        """打印启动信息"""
        self.get_logger().info("=" * 70)
        self.get_logger().info("  Task Layer DataFlow Tester")
        self.get_logger().info("=" * 70)
        self.get_logger().info("")
        self.get_logger().info("Mock Servers/Subscribers 已启动:")
        self.get_logger().info("  [TaskDebug]       /task_debug (订阅)")
        self.get_logger().info("  [PlanMotion]      /plan_motion_action")
        self.get_logger().info("  [ExecutionMotion] /execution_motion_action")
        self.get_logger().info("  [Back2GPState]    /back_to_gp_state")
        self.get_logger().info("  [ArmStates]       /arm_states (10Hz)")
        self.get_logger().info("")
        self.get_logger().info("等待 Task Layer 调用...")
        self.get_logger().info("")
        self.get_logger().info("测试物体 (手术器械) - AUTO 模式时发布:")
        self.get_logger().info("  1. 长剪刀 (long_scissors)     - type: ring")
        self.get_logger().info("  2. 短剪刀 (short_scissors)    - type: ring")
        self.get_logger().info("  3. 短手术钳 (short_forceps)   - type: nonring")
        self.get_logger().info("  4. 平刀 (flat_knife)          - type: nonring")
        self.get_logger().info("  5. 镊子剪 (tweezers_scissors) - type: ring")
        self.get_logger().info("=" * 70)
    
    # ============================================================
    # Task Debug Subscriber Callback
    # ============================================================
    
    def _task_debug_callback(self, msg: String):
        """接收 Task Layer 发布的 Debug 数据"""
        self._debug_msg_count += 1
        
        try:
            data = json.loads(msg.data)
            event = data.get('event', 'unknown')
            payload = data.get('data', {})
            timestamp = data.get('timestamp', '')
            
            # 存储数据 (按顺序)
            with self._debug_data_lock:
                self._debug_events.append({
                    'seq': self._debug_msg_count,
                    'timestamp': timestamp,
                    'event': event,
                    'payload': payload
                })
            
            # 打印简要信息
            self.get_logger().info(f"[DEBUG #{self._debug_msg_count}] Event: {event}")
            
        except json.JSONDecodeError as e:
            self.get_logger().error(f"[TASK_DEBUG] JSON parse error: {e}")
    
    def export_csv(self) -> str:
        """
        导出 CSV 文件
        
        CSV 格式:
        - 每个事件一行主记录
        - 复杂数据展开为多行子记录
        
        Returns:
            导出的文件路径
        """
        timestamp_str = datetime.now().strftime("%Y%m%d_%H%M%S")
        filename = f"task_debug_{timestamp_str}.csv"
        filepath = os.path.join(self._output_dir, filename)
        
        with self._debug_data_lock:
            if not self._debug_events:
                self.get_logger().warn("No debug data to export!")
                return ""
            
            with open(filepath, 'w', newline='', encoding='utf-8') as f:
                writer = csv.writer(f)
                
                # 写入标题行
                writer.writerow(['seq', 'timestamp', 'event', 'category', 'key', 'value', 'detail'])
                
                # 遍历所有事件
                for event_data in self._debug_events:
                    seq = event_data['seq']
                    timestamp = event_data['timestamp']
                    event = event_data['event']
                    payload = event_data['payload']
                    
                    # 根据事件类型展开数据
                    self._write_event_rows(writer, seq, timestamp, event, payload)
        
        self.get_logger().info(f"CSV exported to: {filepath}")
        return filepath
    
    def _write_event_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """根据事件类型写入 CSV 行"""
        
        if event == "handlePTS_complete":
            self._write_handlePTS_rows(writer, seq, timestamp, event, payload)
        elif event == "assignedPTS_complete":
            self._write_assignedPTS_rows(writer, seq, timestamp, event, payload)
        elif event == "plan_motion_init_result":
            self._write_plan_motion_init_rows(writer, seq, timestamp, event, payload)
        elif event == "zone_after_ik_reorder":
            self._write_zone_reorder_rows(writer, seq, timestamp, event, payload)
        elif event.startswith("stage"):
            self._write_stage_rows(writer, seq, timestamp, event, payload)
        elif event.startswith("execute_"):
            self._write_execute_rows(writer, seq, timestamp, event, payload)
        else:
            # 通用处理
            writer.writerow([seq, timestamp, event, 'general', 'raw_payload', 
                           json.dumps(payload, ensure_ascii=False), ''])
    
    def _write_handlePTS_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入 handlePTS 数据"""
        glist = payload.get('glist', {})
        plist = payload.get('plist', {})
        
        # glist 统计
        writer.writerow([seq, timestamp, event, 'glist', 'gTi_count', glist.get('gTi_count', 0), '用户输入抓取点'])
        writer.writerow([seq, timestamp, event, 'glist', 'gTSys_count', glist.get('gTSys_count', 0), '系统生成对称点'])
        writer.writerow([seq, timestamp, event, 'glist', 'gTall_count', glist.get('gTall_count', 0), '融合后总数'])
        
        # gTi 详细
        for i, item in enumerate(glist.get('gTi_items', [])):
            pos = item.get('position', {})
            pos_str = f"({pos.get('x',0):.3f}, {pos.get('y',0):.3f}, {pos.get('z',0):.3f})"
            quat_str = f"({pos.get('qx',0):.4f}, {pos.get('qy',0):.4f}, {pos.get('qz',0):.4f}, {pos.get('qw',1):.4f})"
            writer.writerow([seq, timestamp, event, 'gTi', f'item_{i}', 
                           f"id={item.get('object_id')}, name={item.get('name')}, type={item.get('type')}", 
                           f"pos={pos_str}, quat={quat_str}, conf={item.get('confidence',0):.2f}"])
        
        # gTSys 详细
        for i, item in enumerate(glist.get('gTSys_items', [])):
            pos = item.get('position', {})
            pos_str = f"({pos.get('x',0):.3f}, {pos.get('y',0):.3f}, {pos.get('z',0):.3f})"
            quat_str = f"({pos.get('qx',0):.4f}, {pos.get('qy',0):.4f}, {pos.get('qz',0):.4f}, {pos.get('qw',1):.4f})"
            writer.writerow([seq, timestamp, event, 'gTSys', f'item_{i}', 
                           f"id={item.get('object_id')}, name={item.get('name')}, type={item.get('type')}, source={item.get('source','')}", 
                           f"pos={pos_str}, quat={quat_str}"])
        
        # plist 统计 (PlaceList 结构: target[], offset[])
        writer.writerow([seq, timestamp, event, 'plist', 'target_count', plist.get('target_count', 0), '放置点数量'])
        writer.writerow([seq, timestamp, event, 'plist', 'offset_count', plist.get('offset_count', 0), 'offset后放置点数量'])
        
        # plist target 详细
        for i, item in enumerate(plist.get('target_items', [])):
            pos = item.get('position', {})
            pos_str = f"({pos.get('x',0):.3f}, {pos.get('y',0):.3f}, {pos.get('z',0):.3f})"
            quat_str = f"({pos.get('qx',0):.4f}, {pos.get('qy',0):.4f}, {pos.get('qz',0):.4f}, {pos.get('qw',1):.4f})"
            writer.writerow([seq, timestamp, event, 'plist_target', f'item_{i}', 
                           f"id={item.get('object_id')}, name={item.get('name')}, type={item.get('type')}", 
                           f"pos={pos_str}, quat={quat_str}, conf={item.get('confidence', 0)}"])
    
    def _write_assignedPTS_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入 assignedPTS 数据"""
        zone_summary = payload.get('zone_summary', {})
        zones = payload.get('zones', {})
        
        # Zone 统计
        writer.writerow([seq, timestamp, event, 'zone_summary', 'left_grasp', zone_summary.get('left_grasp', 0), '左区抓取点'])
        writer.writerow([seq, timestamp, event, 'zone_summary', 'right_grasp', zone_summary.get('right_grasp', 0), '右区抓取点'])
        writer.writerow([seq, timestamp, event, 'zone_summary', 'shared_grasp', zone_summary.get('shared_grasp', 0), '共享区抓取点'])
        writer.writerow([seq, timestamp, event, 'zone_summary', 'switch_grasp', zone_summary.get('switch_grasp', 0), '跨区切换抓取点'])
        writer.writerow([seq, timestamp, event, 'zone_summary', 'oob_grasp', zone_summary.get('oob_grasp', 0), '超出边界抓取点'])
        
        # 各 Zone 详细
        for zone_name in ['left', 'right', 'shared', 'switch', 'out_of_boundary']:
            zone_data = zones.get(zone_name, {})
            glist_items = zone_data.get('glist_items', [])  # 使用正确的键名
            plist_items = zone_data.get('plist_items', [])
            
            for i, item in enumerate(glist_items):
                pos = item.get('position', {})
                pos_str = f"({pos.get('x',0):.3f}, {pos.get('y',0):.3f}, {pos.get('z',0):.3f})" if pos else ""
                quat_str = f"({pos.get('qx',0):.4f}, {pos.get('qy',0):.4f}, {pos.get('qz',0):.4f}, {pos.get('qw',1):.4f})" if pos else ""
                writer.writerow([seq, timestamp, event, f'zone_{zone_name}_grasp', f'item_{i}', 
                               f"id={item.get('object_id')}, name={item.get('name')}, type={item.get('type')}", 
                               f"pos={pos_str}, quat={quat_str}, conf={item.get('confidence', 0)}, src={item.get('source', '')}"])
            
            for i, item in enumerate(plist_items):
                pos = item.get('position', {})
                pos_str = f"({pos.get('x',0):.3f}, {pos.get('y',0):.3f}, {pos.get('z',0):.3f})" if pos else ""
                quat_str = f"({pos.get('qx',0):.4f}, {pos.get('qy',0):.4f}, {pos.get('qz',0):.4f}, {pos.get('qw',1):.4f})" if pos else ""
                writer.writerow([seq, timestamp, event, f'zone_{zone_name}_place', f'item_{i}', 
                               f"id={item.get('object_id')}, name={item.get('name')}, type={item.get('type')}", 
                               f"pos={pos_str}, quat={quat_str}"])
    
    def _write_plan_motion_init_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入 PlanMotion INIT 结果"""
        zone = payload.get('zone', '')
        arm = payload.get('arm', '')
        
        writer.writerow([seq, timestamp, event, 'info', 'zone', zone, f'arm={arm}'])
        
        # Grasp IK 结果
        for i, ik in enumerate(payload.get('grasp_ik_results', [])):
            writer.writerow([seq, timestamp, event, 'grasp_ik', f'item_{i}', 
                           f"id={ik.get('object_id')}, success={ik.get('ik_success')}", 
                           f"cost={ik.get('cost_total', 'N/A')}"])
        
        # Place IK 结果
        for i, ik in enumerate(payload.get('place_ik_results', [])):
            writer.writerow([seq, timestamp, event, 'place_ik', f'item_{i}', 
                           f"id={ik.get('object_id')}, success={ik.get('ik_success')}", 
                           f"cost={ik.get('cost_total', 'N/A')}"])
    
    def _write_zone_reorder_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入 Zone IK 重排序数据"""
        zone_name = payload.get('zone_name', '')
        zone_data = payload.get('zone_data', {})
        
        writer.writerow([seq, timestamp, event, 'info', 'zone_name', zone_name, 'IK重排序后'])
        
        for i, item in enumerate(zone_data.get('glist_target', [])):
            ik_info = item.get('grasp_ik_info', {})
            writer.writerow([seq, timestamp, event, 'sorted_grasp', f'item_{i}', 
                           f"id={item.get('object_id')}, name={item.get('name')}", 
                           f"ik_cost={ik_info.get('cost_total', 'N/A')}"])
    
    def _write_stage_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入 Stage 相关数据"""
        # 将 payload 展平写入
        for key, value in payload.items():
            if isinstance(value, (dict, list)):
                value_str = json.dumps(value, ensure_ascii=False)
            else:
                value_str = str(value)
            writer.writerow([seq, timestamp, event, 'stage_data', key, value_str, ''])
    
    def _write_execute_rows(self, writer, seq: int, timestamp: str, event: str, payload: Dict):
        """写入执行相关数据"""
        for key, value in payload.items():
            writer.writerow([seq, timestamp, event, 'execute_data', key, str(value), ''])
    
    # ============================================================
    # PlanMotion Action Server Callbacks
    # ============================================================
    
    def _plan_motion_goal_callback(self, goal_request):
        """PlanMotion Goal 接收回调"""
        self._plan_motion_count += 1
        self._received_plan_goals.append(goal_request)
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info(f"  [PLAN_MOTION GOAL #{self._plan_motion_count}] Received!")
        self.get_logger().info("=" * 70)
        
        # 打印 Goal 内容
        self._print_plan_motion_goal(goal_request)
        
        return GoalResponse.ACCEPT
    
    def _plan_motion_cancel_callback(self, goal_handle):
        """PlanMotion 取消回调"""
        self.get_logger().info("  [PLAN_MOTION] Cancel requested")
        return CancelResponse.ACCEPT
    
    async def _plan_motion_execute_callback(self, goal_handle):
        """
        PlanMotion 执行回调 - 返回模拟结果
        
        根据 action_comp.stage:
        - INIT: 返回 object_ik_sorted[] (IK 排序结果)
        - EVALUATE: 返回 plan_info[] (规划结果的 planINFO)
        """
        goal = goal_handle.request
        stage = goal.action_comp.stage.upper() if goal.action_comp else "INIT"
        
        self.get_logger().info(f"")
        self.get_logger().info(f"  [PLAN_MOTION EXECUTE] stage={stage}")
        
        # 发送 Feedback
        feedback = PlanMotion.Feedback()
        feedback.header = self._create_header()
        feedback.action_info = goal.action_info
        feedback.action_comp = goal.action_comp
        feedback.plan_status = PlanStatus()
        feedback.plan_status.object_info = ObjectInfo()
        feedback.plan_status.info = f"Processing {len(goal.plan_target)} targets"
        goal_handle.publish_feedback(feedback)
        
        # 模拟处理时间
        await self._async_sleep(0.5)
        
        # 构建 Result
        result = PlanMotion.Result()
        result.header = self._create_header()
        result.action_info = goal.action_info
        
        if stage == "INIT":
            # 返回 object_ik_sorted
            result.object_ik_sorted = self._create_mock_ik_sorted(goal.plan_target)
            self.get_logger().info(f"")
            self.get_logger().info(f"  [PLAN_MOTION RESULT - INIT]")
            self.get_logger().info(f"    object_ik_sorted count: {len(result.object_ik_sorted)}")
            for i, ik in enumerate(result.object_ik_sorted):
                self.get_logger().info(f"    --- object_ik_sorted[{i}] ---")
                self.get_logger().info(f"      object_id: {ik.object_info.object_id}")
                self.get_logger().info(f"      ik_success: {ik.ik_success}")
                self.get_logger().info(f"      q_sol_id: {ik.q_sol_id}")
                self.get_logger().info(f"      arm: {ik.action_comp.arm}")
                self.get_logger().info(f"      cost_offset: {ik.ik_offset_comp.cost_total:.3f}")
                self.get_logger().info(f"      cost_target: {ik.ik_target_comp.cost_total:.3f}")
        else:
            # EVALUATE: 返回 plan_info
            result.plan_info = self._create_mock_plan_info(goal.plan_target, goal.action_info)
            self.get_logger().info(f"")
            self.get_logger().info(f"  [PLAN_MOTION RESULT - EVALUATE]")
            self.get_logger().info(f"    plan_info count: {len(result.plan_info)}")
            for i, plan in enumerate(result.plan_info):
                self.get_logger().info(f"    --- plan_info[{i}] ---")
                self.get_logger().info(f"      object_id: {plan.object_info.object_id}")
                self.get_logger().info(f"      traj_id: {plan.traj_id}")
                self.get_logger().info(f"      traj_planner: {plan.traj_planner}")
                self.get_logger().info(f"      plan_time: {plan.plan_time:.3f}s")
                self.get_logger().info(f"      traj_distance: {plan.traj_distance:.3f}")
        
        goal_handle.succeed()
        
        self.get_logger().info(f"  [PLAN_MOTION] Completed")
        self.get_logger().info("")
        
        return result
    
    def _print_plan_motion_goal(self, goal):
        """打印 PlanMotion Goal 内容"""
        self.get_logger().info("")
        self.get_logger().info("  [PLAN_MOTION GOAL CONTENTS]")
        self.get_logger().info(f"    header.frame_id: {goal.header.frame_id}")
        self.get_logger().info(f"    action_info.scene_id: {goal.action_info.scene_id}")
        self.get_logger().info(f"    action_info.stage_id: {goal.action_info.stage_id}")
        self.get_logger().info(f"    action_info.op_id: {goal.action_info.op_id}")
        self.get_logger().info(f"    action_comp.type: {goal.action_comp.type}")
        self.get_logger().info(f"    action_comp.stage: {goal.action_comp.stage}")
        self.get_logger().info(f"    action_comp.arm: {goal.action_comp.arm}")
        self.get_logger().info("")
        
        self.get_logger().info(f"  [PLAN_TARGETS] count: {len(goal.plan_target)}")
        for i, target in enumerate(goal.plan_target):
            self.get_logger().info(f"    --- plan_target[{i}] ---")
            self.get_logger().info(f"      object_info.object_id: {target.object_info.object_id}")
            self.get_logger().info(f"      object_info.object_class.name: {target.object_info.object_class.name}")
            self.get_logger().info(f"      object_info.object_class.type: {target.object_info.object_class.type}")
            
            if target.object_pose and target.object_pose.pose:
                pose = target.object_pose.pose
                self.get_logger().info(f"      object_pose.position: ({pose.position.x:.3f}, {pose.position.y:.3f}, {pose.position.z:.3f})")
                self.get_logger().info(f"      object_pose.quaternion: ({pose.orientation.x:.3f}, {pose.orientation.y:.3f}, "
                                       f"{pose.orientation.z:.3f}, {pose.orientation.w:.3f})")
            
            self.get_logger().info(f"      h_offset_enable: {target.h_offset_enable}")
            self.get_logger().info(f"      h_offset_type: {target.h_offset_type}")
    
    def _create_mock_ik_sorted(self, plan_targets: List[PlanTarget]) -> List[ObjectIKSorted]:
        """创建模拟的 IK 排序结果"""
        result = []
        for i, target in enumerate(plan_targets):
            ik_sorted = ObjectIKSorted()
            ik_sorted.ik_success = True
            ik_sorted.object_info = target.object_info
            ik_sorted.action_info = ActionInfo(scene_id=1, stage_id=1, op_id=i+1)
            ik_sorted.action_comp = ActionComp(
                type="GRASP",
                stage="IK",
                arm="LEFT" if i % 2 == 0 else "RIGHT"
            )
            ik_sorted.q_sol_id = i + 1
            ik_sorted.q_offset = [0.0] * 7  # 7 DOF
            ik_sorted.q_target = [0.1 * (j+1) for j in range(7)]
            
            # IK 代价
            ik_sorted.ik_offset_comp = IKJointsComp()
            ik_sorted.ik_offset_comp.cost_total = 0.5 + i * 0.1
            ik_sorted.ik_target_comp = IKJointsComp()
            ik_sorted.ik_target_comp.cost_total = 0.4 + i * 0.1
            
            result.append(ik_sorted)
        return result
    
    def _create_mock_plan_info(self, plan_targets: List[PlanTarget], action_info: ActionInfo) -> List[PlanOneInfo]:
        """创建模拟的规划结果"""
        result = []
        for i, target in enumerate(plan_targets):
            plan_info = PlanOneInfo()
            plan_info.object_info = target.object_info
            plan_info.action_info = action_info
            plan_info.action_comp = ActionComp(type="GRASP", stage="PLANNED", arm="LEFT" if i % 2 == 0 else "RIGHT")
            plan_info.traj_id = i + 100  # 模拟轨迹 ID
            plan_info.traj_planner = "mock_planner"
            plan_info.plan_time = 0.1
            plan_info.traj_distance = 0.5
            result.append(plan_info)
        return result
    
    # ============================================================
    # ExecutionMotion Action Server Callbacks
    # ============================================================
    
    def _execution_motion_goal_callback(self, goal_request):
        """ExecutionMotion Goal 接收回调"""
        self._execution_motion_count += 1
        self._received_exec_goals.append(goal_request)
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info(f"  [EXECUTION_MOTION GOAL #{self._execution_motion_count}] Received!")
        self.get_logger().info("=" * 70)
        
        # 打印 Goal 内容
        self._print_execution_motion_goal(goal_request)
        
        return GoalResponse.ACCEPT
    
    def _execution_motion_cancel_callback(self, goal_handle):
        """ExecutionMotion 取消回调"""
        self.get_logger().info("  [EXECUTION_MOTION] Cancel requested")
        return CancelResponse.ACCEPT
    
    async def _execution_motion_execute_callback(self, goal_handle):
        """
        ExecutionMotion 执行回调 - 返回模拟结果
        
        模拟 5 阶段执行:
        - Phase 1: Grasp 接近
        - Phase 2: Gripper 关闭
        - Phase 3: Grasp 离开 + Place 接近
        - Phase 4: Gripper 打开
        - Phase 5: Place 离开
        """
        goal = goal_handle.request
        
        self.get_logger().info(f"")
        self.get_logger().info(f"  [EXECUTION_MOTION EXECUTE] Starting 5-phase execution...")
        
        # 发送 5 个阶段的 Feedback
        phases = [
            "Phase 1: Grasp approach",
            "Phase 2: Gripper close",
            "Phase 3: Grasp depart + Place approach",
            "Phase 4: Gripper open",
            "Phase 5: Place depart"
        ]
        
        for i, phase_name in enumerate(phases):
            feedback = ExecutionMotion.Feedback()
            feedback.header_a = self._create_header()
            feedback.action_info_a = ActionInfo(scene_id=1, stage_id=i+1, op_id=1)
            feedback.action_comp_a = ActionComp(type="EXECUTE", stage=f"PHASE_{i+1}", arm="LEFT")
            feedback.execute_status_a = ExecuteStatus()
            feedback.execute_status_a.object_info = ObjectInfo()
            feedback.execute_status_a.time_use = float(i * 0.3)
            feedback.execute_status_a.info = phase_name
            feedback.execute_status_a.current_phase = i + 1
            feedback.execute_status_a.success = False
            
            feedback.header_b = self._create_header()
            feedback.action_info_b = ActionInfo(scene_id=1, stage_id=i+1, op_id=1)
            feedback.action_comp_b = ActionComp(type="EXECUTE", stage=f"PHASE_{i+1}", arm="RIGHT")
            feedback.execute_status_b = ExecuteStatus()
            feedback.execute_status_b.object_info = ObjectInfo()
            feedback.execute_status_b.time_use = float(i * 0.3)
            feedback.execute_status_b.info = phase_name
            feedback.execute_status_b.current_phase = i + 1
            feedback.execute_status_b.success = False
            
            goal_handle.publish_feedback(feedback)
            self.get_logger().info(f"    -> {phase_name}")
            await self._async_sleep(0.3)
        
        # 构建 Result
        result = ExecutionMotion.Result()
        
        result.header_a = self._create_header()
        result.execute_msg_a = ExecuteMsg()
        result.execute_msg_a.success = True
        result.execute_msg_a.plan_info = goal.plan_info_a
        
        result.header_b = self._create_header()
        result.execute_msg_b = ExecuteMsg()
        result.execute_msg_b.success = True
        result.execute_msg_b.plan_info = goal.plan_info_b
        
        goal_handle.succeed()
        
        self.get_logger().info(f"")
        self.get_logger().info(f"  [EXECUTION_MOTION RESULT]")
        self.get_logger().info(f"    type_A (LEFT): success={result.execute_msg_a.success}")
        if goal.plan_info_a and goal.plan_info_a.object_info:
            self.get_logger().info(f"      object_id: {goal.plan_info_a.object_info.object_id}")
            self.get_logger().info(f"      traj_id: {goal.plan_info_a.traj_id}")
        self.get_logger().info(f"    type_B (RIGHT): success={result.execute_msg_b.success}")
        if goal.plan_info_b and goal.plan_info_b.object_info:
            self.get_logger().info(f"      object_id: {goal.plan_info_b.object_info.object_id}")
            self.get_logger().info(f"      traj_id: {goal.plan_info_b.traj_id}")
        self.get_logger().info(f"  [EXECUTION_MOTION] Completed")
        self.get_logger().info("")
        
        return result
    
    def _print_execution_motion_goal(self, goal):
        """打印 ExecutionMotion Goal 内容"""
        self.get_logger().info("")
        self.get_logger().info("  [EXECUTION_MOTION GOAL CONTENTS]")
        
        # type_A (左臂)
        self.get_logger().info("  --- type_A (LEFT arm) ---")
        self.get_logger().info(f"    header_a.frame_id: {goal.header_a.frame_id}")
        if goal.plan_info_a and goal.plan_info_a.object_info:
            self.get_logger().info(f"    plan_info_a.object_info.object_id: {goal.plan_info_a.object_info.object_id}")
            self.get_logger().info(f"    plan_info_a.traj_id: {goal.plan_info_a.traj_id}")
            self.get_logger().info(f"    plan_info_a.traj_planner: {goal.plan_info_a.traj_planner}")
        else:
            self.get_logger().info("    plan_info_a: (empty)")
        
        # type_B (右臂)
        self.get_logger().info("  --- type_B (RIGHT arm) ---")
        self.get_logger().info(f"    header_b.frame_id: {goal.header_b.frame_id}")
        if goal.plan_info_b and goal.plan_info_b.object_info:
            self.get_logger().info(f"    plan_info_b.object_info.object_id: {goal.plan_info_b.object_info.object_id}")
            self.get_logger().info(f"    plan_info_b.traj_id: {goal.plan_info_b.traj_id}")
            self.get_logger().info(f"    plan_info_b.traj_planner: {goal.plan_info_b.traj_planner}")
        else:
            self.get_logger().info("    plan_info_b: (empty)")
    
    # ============================================================
    # Back2GPState Service Callback
    # ============================================================
    
    def _back_to_gp_callback(self, request, response):
        """Back2GPState Service 回调"""
        self._back_to_gp_count += 1
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info(f"  [BACK_TO_GP_STATE #{self._back_to_gp_count}] Service called!")
        self.get_logger().info("=" * 70)
        
        # 模拟处理
        time.sleep(0.2)
        
        response.success = True
        response.message = "Mock: Returned to GP state successfully"
        
        self.get_logger().info(f"    -> success: {response.success}")
        self.get_logger().info(f"    -> message: {response.message}")
        self.get_logger().info("")
        
        return response
    
    # ============================================================
    # ArmStates Publisher
    # ============================================================
    
    def _publish_arm_states(self):
        """定期发布 ArmStates"""
        msg = ArmStates()
        msg.header = self._create_header()
        msg.arm_model = "G1_Dual_Arm"
        msg.arm_status = ArmStatus()
        msg.arm_status.left = "READY"
        msg.arm_status.right = "READY"
        
        self._arm_states_pub.publish(msg)
    
    # ============================================================
    # YOLO Publisher (复用 test_interface_layer 逻辑)
    # ============================================================
    
    def start_yolo_publishing(self):
        """开始发布 YOLO 数据"""
        if self._yolo_publishing:
            self.get_logger().info("YOLO publishing already started")
            return
        
        self._yolo_publishing = True
        self._yolo_msg_count = 0
        
        # 创建定时器 (1Hz)
        self._yolo_timer = self.create_timer(
            1.0,
            self._publish_yolo_data,
            callback_group=self._callback_group
        )
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  [YOLO] Started publishing (1Hz)")
        self.get_logger().info("=" * 70)
    
    def stop_yolo_publishing(self):
        """停止发布 YOLO 数据"""
        if not self._yolo_publishing:
            self.get_logger().info("YOLO publishing not started")
            return
        
        self._yolo_publishing = False
        if self._yolo_timer:
            self._yolo_timer.cancel()
            self._yolo_timer = None
        
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  [YOLO] Stopped publishing")
        self.get_logger().info(f"  Total messages sent: {self._yolo_msg_count}")
        self.get_logger().info("=" * 70)
    
    def _publish_yolo_data(self):
        """发布模拟 YOLO 数据 (5 个手术器械)"""
        surgical_instruments = [
            # (object_id, name, type, x, y, z, confidence)
            (1, "long_scissors", "ring", 0.30, 0.12, 0.015, 0.95),
            (2, "short_scissors", "ring", 0.32, -0.17, 0.015, 0.92),
            (3, "short_forceps", "nonring", 0.30, 0.10, 0.015, 0.88),
            (4, "flat_knife", "nonring", 0.28, -0.10, 0.015, 0.91),
            (5, "tweezers_scissors", "ring", 0.29, 0.11, 0.015, 0.89),
        ]
        
        # 注意：不再发送 object_id=0 的清空信号
        # Interface Layer 现在使用明确的 clear/start/stop 方法管理缓存
        
        # 发布 5 个器械
        for obj_id, name, obj_type, x, y, z, confidence in surgical_instruments:
            msg = YoloGraspPose()
            
            # YoloGraspPose fields: object_id, name, type, pose_stamped, confidence
            msg.object_id = obj_id
            msg.name = name
            msg.type = obj_type
            
            # PoseStamped
            msg.pose_stamped = PoseStamped()
            msg.pose_stamped.header = self._create_header()
            msg.pose_stamped.pose = Pose()
            msg.pose_stamped.pose.position = Point(x=x, y=y, z=z)
            msg.pose_stamped.pose.orientation = Quaternion(x=0.0, y=0.0, z=0.0, w=1.0)
            
            # Confidence
            msg.confidence = confidence
            
            self._yolo_pub.publish(msg)
        
        self._yolo_msg_count += 1
        
        # 每 5 次打印一次状态
        if self._yolo_msg_count % 5 == 0:
            self.get_logger().info(f"  [YOLO] Published batch #{self._yolo_msg_count} (5 instruments)")
    
    # ============================================================
    # 辅助方法
    # ============================================================
    
    def _create_header(self) -> Header:
        """创建 Header"""
        header = Header()
        header.stamp = self.get_clock().now().to_msg()
        header.frame_id = "torso_link"
        return header
    
    async def _async_sleep(self, seconds: float):
        """异步等待 (ROS 2 兼容)"""
        # ROS 2 executor 不使用标准 asyncio event loop
        # 使用同步 sleep 代替
        time.sleep(seconds)
    
    def print_statistics(self):
        """打印统计信息"""
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("  [STATISTICS]")
        self.get_logger().info("=" * 70)
        self.get_logger().info(f"    PlanMotion calls:      {self._plan_motion_count}")
        self.get_logger().info(f"    ExecutionMotion calls: {self._execution_motion_count}")
        self.get_logger().info(f"    Back2GPState calls:    {self._back_to_gp_count}")
        self.get_logger().info(f"    YOLO batches sent:     {self._yolo_msg_count}")
        self.get_logger().info(f"    Debug messages recv:   {self._debug_msg_count}")
        with self._debug_data_lock:
            self.get_logger().info(f"    Debug event types:     {len(self._debug_data)}")
        self.get_logger().info("=" * 70)
    
    def reset_statistics(self):
        """重置统计"""
        self._plan_motion_count = 0
        self._execution_motion_count = 0
        self._back_to_gp_count = 0
        self._yolo_msg_count = 0
        self._debug_msg_count = 0
        self._received_plan_goals.clear()
        self._received_exec_goals.clear()
        
        with self._debug_data_lock:
            self._debug_events.clear()
        
        self.get_logger().info("")
        self.get_logger().info("  [RESET] Statistics and debug data cleared")


def main(args=None):
    rclpy.init(args=args)
    
    node = TaskLayerDataFlowTester()
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    
    # 启动用户输入线程
    def user_input_thread():
        print("\n" + "=" * 70)
        print("  Task Layer DataFlow Tester")
        print("=" * 70)
        print("  Commands:")
        print("    [P] Start YOLO publishing (1Hz)")
        print("    [S] Stop YOLO publishing")
        print("    [C] Export CSV file (for review)")
        print("    [T] Print statistics")
        print("    [R] Reset all data")
        print("    [Q] Quit")
        print("=" * 70)
        print(f"  CSV output dir: {node._output_dir}")
        print("=" * 70 + "\n")
        
        while rclpy.ok():
            try:
                cmd = input("Enter command: ").strip().upper()
                
                if cmd == 'P':
                    node.start_yolo_publishing()
                elif cmd == 'S':
                    node.stop_yolo_publishing()
                elif cmd == 'C':
                    filepath = node.export_csv()
                    if filepath:
                        print(f"\n  CSV file saved: {filepath}\n")
                elif cmd == 'T':
                    node.print_statistics()
                elif cmd == 'R':
                    node.reset_statistics()
                elif cmd == 'Q':
                    print("\nShutting down...")
                    break
                else:
                    print(f"Unknown command: {cmd}")
                    
            except EOFError:
                break
            except KeyboardInterrupt:
                break
        
        rclpy.shutdown()
    
    input_thread = threading.Thread(target=user_input_thread, daemon=True)
    input_thread.start()
    
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()


if __name__ == '__main__':
    main()
