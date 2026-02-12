"""
g1_strategy.nodes.g1_strategy_task
==================================

高层-任务决策层 Task 节点 (V2.0)

根据架构设计文档定义 (高层-任务决策层g1_strategy_task.md V1.6):

接口:
- Action Server: /strategy_task_action (StrategyTask)
- Action Client: /plan_motion_action (PlanMotion)
- Action Client: /execution_motion_action (ExecutionMotion)
- Service Client: /back_to_gp_state (Back2GPState)
- Topic Sub: /arm_states (ArmStates)

Debug Topics:
- task_debug: 精简事件通知 (轻量级监控)
- task_debug/bulk_data: gTi[], workzone 等大数据 (离线分析)
- task_debug/plan_motion_goal: PlanMotion Goal 数据
- task_debug/plan_motion_result: PlanMotion Result 数据
- task_debug/execution_motion_goal: ExecutionMotion Goal 数据
- task_debug/execution_motion_result: ExecutionMotion Result 数据

Stage 流程:
1. stage_pointsAllocation(): 抓放点分区
2. stage_armsAllocation(armNum): 双臂执行作业
3. stage_armReset(): 双臂回到指定位置
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer, ActionClient, CancelResponse, GoalResponse
from rclpy.action.server import ServerGoalHandle
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor

from std_msgs.msg import Header, String
from builtin_interfaces.msg import Time

# 导入消息类型
from g1_interfaces.action import StrategyTask, PlanMotion, ExecutionMotion
from g1_interfaces.srv import Back2GPState
from g1_interfaces.msg import (
    ActionInfo, ActionComp, TaskStatus,
    GraspTarget, PlaceTarget, PlanTarget,
    ObjectInfo, ObjectClass,
    ArmStates, PlanOneInfo
)

# 导入 utils 模块
from ..utils.task_stages import TaskStageManager, StageResult, StageStatus
from ..utils.target_lists import HOffset
from ..utils.work_zone import WorkZoneManager, ZoneBoundary, reset_work_zone_manager
from ..utils.debug_publishers import DebugPublisherManager

from typing import Optional, Dict, Any, List
import asyncio
import threading
import json
import csv
import os
from datetime import datetime
from dataclasses import dataclass, field


# ==================== CSV 数据存储类 ====================

@dataclass
class TrajRecord:
    """单条轨迹记录"""
    timestamp: str
    stage: str
    object_id: int
    object_name: str
    arm: str
    arm_num: str = "single"  # V2.4: 添加 single/multi 模式
    action_type: str = "both"  # "grasp" / "place" / "both"
    traj_planner: str = ""
    plan_time: float = 0.0
    traj_distance: float = 0.0
    traj_id: int = -1
    traj_duration: float = 0.0
    max_velocity: float = 0.0
    avg_velocity: float = 0.0
    num_points: int = 0
    success: bool = True  # 执行成功标志
    error_info: str = ""  # 错误信息


@dataclass
class IKRecord:
    """单条 IK 记录"""
    timestamp: str
    stage: str
    object_id: int
    object_name: str
    arm: str
    ik_success: bool
    sort_cost: float
    grasp_target_variant: str
    grasp_offset_variant: str
    grasp_total_cost: float
    place_total_cost: float
    error_info: str = ""  # 错误信息


class TrajInfoSaver:
    """轨迹信息存储器
    
    收集 PlanMsg 和 PlanOneInfo 数据，导出为 CSV
    """
    
    def __init__(self, output_dir: str = ""):
        self.records: List[TrajRecord] = []
        self.output_dir = output_dir or os.path.join(
            os.path.dirname(__file__), '..', '..', '..', '..', 'output'
        )
        os.makedirs(self.output_dir, exist_ok=True)
    
    def add_record(
        self,
        stage: str,
        plan_info: Any,
        plan_msg: Any = None,
        arm: str = "",
        arm_num: str = "single",  # V2.4: 添加 arm_num
        action_type: str = "both",
        success: bool = True,
        error_info: str = ""  # V2.4: 添加错误信息
    ) -> None:
        """添加一条轨迹记录"""
        record = TrajRecord(
            timestamp=datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f"),
            stage=stage,
            object_id=getattr(plan_info.object_info, 'object_id', -1) if hasattr(plan_info, 'object_info') else -1,
            object_name=getattr(plan_info.object_info.object_class, 'name', '') if hasattr(plan_info, 'object_info') and hasattr(plan_info.object_info, 'object_class') else '',
            arm=arm or (getattr(plan_info.action_comp, 'arm', '') if hasattr(plan_info, 'action_comp') else ''),
            arm_num=arm_num,
            action_type=action_type,
            traj_planner=getattr(plan_info, 'traj_planner', ''),
            plan_time=getattr(plan_info, 'plan_time', 0.0),
            traj_distance=getattr(plan_info, 'traj_distance', 0.0),
            traj_id=getattr(plan_info, 'traj_id', -1),
            traj_duration=getattr(plan_info, 'traj_duration', 0.0),
            max_velocity=getattr(plan_info, 'max_velocity', 0.0),
            avg_velocity=getattr(plan_info, 'avg_velocity', 0.0),
            num_points=getattr(plan_info, 'num_points', 0),
            success=success,
            error_info=error_info
        )
        self.records.append(record)
    
    def export_csv(self) -> str:
        """导出 CSV 并清空缓存，返回文件路径"""
        if not self.records:
            return ""
        
        filename = f"trajectory_task_information_{datetime.now().strftime('%Y-%m-%d_%H-%M-%S')}.csv"
        filepath = os.path.join(self.output_dir, filename)
        
        with open(filepath, 'w', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            # 写入表头 (V2.4: 添加 arm_num 和 error_info)
            writer.writerow([
                'timestamp', 'stage', 'object_id', 'object_name', 'arm', 'arm_num',
                'action_type', 'traj_planner', 'plan_time', 'traj_distance',
                'traj_id', 'traj_duration', 'max_velocity', 'avg_velocity', 
                'num_points', 'success', 'error_info'
            ])
            # 写入数据
            for r in self.records:
                writer.writerow([
                    r.timestamp, r.stage, r.object_id, r.object_name, r.arm, r.arm_num,
                    r.action_type, r.traj_planner, r.plan_time, r.traj_distance,
                    r.traj_id, r.traj_duration, r.max_velocity, r.avg_velocity, 
                    r.num_points, r.success, r.error_info
                ])
        
        self.records.clear()
        return filepath
    
    def count(self) -> int:
        return len(self.records)


class IKInfoSaver:
    """IK 信息存储器
    
    收集 ObjectIKSorted 数据，导出为 CSV
    """
    
    def __init__(self, output_dir: str = ""):
        self.records: List[IKRecord] = []
        self.output_dir = output_dir or os.path.join(
            os.path.dirname(__file__), '..', '..', '..', '..', 'output'
        )
        os.makedirs(self.output_dir, exist_ok=True)
    
    def add_record(self, stage: str, ik_sorted: Any, arm: str = "", error_info: str = "") -> None:
        """添加一条 IK 记录
        
        Args:
            stage: 阶段名称
            ik_sorted: IK 排序结果对象
            arm: 手臂标识 (LEFT/RIGHT)
            error_info: 错误信息 (可选)
        """
        record = IKRecord(
            timestamp=datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f"),
            stage=stage,
            object_id=getattr(ik_sorted.object_info, 'object_id', -1) if hasattr(ik_sorted, 'object_info') else -1,
            object_name=getattr(ik_sorted.object_info.object_class, 'name', '') if hasattr(ik_sorted, 'object_info') and hasattr(ik_sorted.object_info, 'object_class') else '',
            arm=arm or (getattr(ik_sorted.action_comp, 'arm', '') if hasattr(ik_sorted, 'action_comp') else ''),
            ik_success=getattr(ik_sorted, 'ik_success', False),
            sort_cost=getattr(ik_sorted, 'sort_cost', 0.0),
            grasp_target_variant=getattr(ik_sorted, 'grasp_target_variant', ''),
            grasp_offset_variant=getattr(ik_sorted, 'grasp_offset_variant', ''),
            grasp_total_cost=getattr(ik_sorted, 'grasp_total_cost', 0.0),
            place_total_cost=getattr(ik_sorted, 'place_total_cost', 0.0),
            error_info=error_info
        )
        self.records.append(record)
    
    def export_csv(self) -> str:
        """导出 CSV 并清空缓存，返回文件路径"""
        if not self.records:
            return ""
        
        filename = f"iksolve_task_information_{datetime.now().strftime('%Y-%m-%d_%H-%M-%S')}.csv"
        filepath = os.path.join(self.output_dir, filename)
        
        with open(filepath, 'w', newline='') as f:
            writer = csv.writer(f)
            # 写入表头
            writer.writerow([
                'timestamp', 'stage', 'object_id', 'object_name', 'arm',
                'ik_success', 'sort_cost', 'grasp_target_variant', 'grasp_offset_variant',
                'grasp_total_cost', 'place_total_cost', 'error_info'
            ])
            # 写入数据
            for r in self.records:
                writer.writerow([
                    r.timestamp, r.stage, r.object_id, r.object_name, r.arm,
                    r.ik_success, r.sort_cost, r.grasp_target_variant, r.grasp_offset_variant,
                    r.grasp_total_cost, r.place_total_cost, r.error_info
                ])
        
        self.records.clear()
        return filepath
    
    def count(self) -> int:
        return len(self.records)


class G1StrategyTask(Node):
    """
    G1 Strategy Task 节点
    
    负责:
    1. 接收 Interface 层的任务 (StrategyTask Action)
    2. 执行 Stage 1-3 流程
    3. 调用 Executor 进行规划和执行
    4. 管理 scene_id 和任务状态
    """
    
    def __init__(self) -> None:
        super().__init__("g1_strategy_task")
        
        # 参数
        self._declare_parameters()
        
        # 回调组 (允许并行)
        self._callback_group = ReentrantCallbackGroup()
        
        # 状态变量
        self._scene_id: Optional[int] = None
        self._current_stage_id: int = 0
        self._op_id_counter: int = 0
        self._cancel_requested: bool = False
        self._arm_states: Optional[ArmStates] = None
        
        # Stage 管理器
        h_offset = HOffset(
            grasp=self.get_parameter('h_offset_grasp').value,
            place=self.get_parameter('h_offset_place').value
        )
        boundary = ZoneBoundary(
            x_min=self.get_parameter('zone_x_min').value,
            x_max=self.get_parameter('zone_x_max').value,
            y_min=self.get_parameter('zone_y_min').value,
            y_max=self.get_parameter('zone_y_max').value,
            z_min=self.get_parameter('zone_z_min').value,
            z_max=self.get_parameter('zone_z_max').value,
            y_left=self.get_parameter('zone_y_left').value,
            y_right=self.get_parameter('zone_y_right').value
        )
        self._wz_manager = reset_work_zone_manager(boundary)
        self._stage_manager = TaskStageManager(h_offset, self._wz_manager)
        
        # ==================== CSV 数据收集器 ====================
        output_dir = os.path.join(
            os.path.dirname(__file__), '..', '..', '..', '..', 'output'
        )
        self._traj_saver = TrajInfoSaver(output_dir)
        self._ik_saver = IKInfoSaver(output_dir)
        self._total_objects_count: int = 0  # 用于判断任务是否完成
        self._executed_objects_count: int = 0  # 已执行的物体数量
        
        # 设置 Stage 回调
        self._stage_manager.set_callbacks(
            plan_motion=self._plan_motion_async,
            execute_motion=self._execute_motion_async,
            back_to_gp=self._back_to_gp_async,
            check_arm_states=self._check_arm_states_async,
            feedback=self._send_feedback_async,
            debug_publish=self._publish_debug_data,
            bulk_data_publish=self._publish_bulk_data
        )
        
        # ==================== ROS 接口 ====================
        
        # Action Server: StrategyTask
        self._strategy_task_server = ActionServer(
            self,
            StrategyTask,
            'strategy_task_action',
            execute_callback=self._execute_strategy_task,
            goal_callback=self._goal_callback,
            cancel_callback=self._cancel_callback,
            callback_group=self._callback_group
        )
        
        # Action Client: PlanMotion
        self._plan_motion_client = ActionClient(
            self,
            PlanMotion,
            'plan_motion_action',
            callback_group=self._callback_group
        )
        
        # Action Client: ExecutionMotion
        self._execution_motion_client = ActionClient(
            self,
            ExecutionMotion,
            'execution_motion_action',
            callback_group=self._callback_group
        )
        
        # Service Client: Back2GPState
        self._back_to_gp_client = self.create_client(
            Back2GPState,
            'back_to_gp_state',
            callback_group=self._callback_group
        )
        
        # Topic Subscriber: ArmStates
        self._arm_states_sub = self.create_subscription(
            ArmStates,
            'arm_states',
            self._arm_states_callback,
            10,
            callback_group=self._callback_group
        )
        
        # ==================== Debug Topics ====================
        # 精简事件 topic (轻量级监控)
        self._debug_pub = self.create_publisher(
            String, 'task_debug', 10
        )
        
        # 大数据 topic (包含 gTi[], workzone pose 等完整数据)
        self._debug_bulk_data_pub = self.create_publisher(
            String, 'task_debug/bulk_data', 10
        )
        
        # Action 数据 topics
        self._debug_plan_goal_pub = self.create_publisher(
            String, 'task_debug/plan_motion_goal', 10
        )
        self._debug_plan_result_pub = self.create_publisher(
            String, 'task_debug/plan_motion_result', 10
        )
        self._debug_exec_goal_pub = self.create_publisher(
            String, 'task_debug/execution_motion_goal', 10
        )
        self._debug_exec_result_pub = self.create_publisher(
            String, 'task_debug/execution_motion_result', 10
        )
        
        # Debug Publisher Manager (集中管理 debug 发布)
        self._debug_manager = DebugPublisherManager(
            get_clock=self.get_clock,
            get_logger=self.get_logger
        )
        self._debug_manager.set_publishers(
            debug_pub=self._debug_pub,
            bulk_data_pub=self._debug_bulk_data_pub,
            plan_goal_pub=self._debug_plan_goal_pub,
            plan_result_pub=self._debug_plan_result_pub,
            exec_goal_pub=self._debug_exec_goal_pub,
            exec_result_pub=self._debug_exec_result_pub
        )
        
        # 当前 Goal Handle
        self._current_goal_handle: Optional[ServerGoalHandle] = None
        
        self.get_logger().info("g1_strategy_task started")
    
    def _declare_parameters(self) -> None:
        """声明节点参数"""
        # h_offset 参数
        self.declare_parameter('h_offset_grasp', 0.03)  # 30mm
        self.declare_parameter('h_offset_place', 0.02)  # 20mm (V2.0: 从30mm减至20mm，避免place_offset超出IK可解区域)
        
        # 工作区边界参数
        self.declare_parameter('zone_x_min', 0.2)
        self.declare_parameter('zone_x_max', 3.5)
        self.declare_parameter('zone_y_min', -3.0)
        self.declare_parameter('zone_y_max', 3.0)
        self.declare_parameter('zone_z_min', -1.0)
        self.declare_parameter('zone_z_max', 3.0)
        self.declare_parameter('zone_y_left', 0.1)
        self.declare_parameter('zone_y_right', -0.1)
    
    # ==================== Action Server 回调 ====================
    
    def _goal_callback(self, goal_request) -> GoalResponse:
        """处理 Goal 请求"""
        self.get_logger().info(f"Received goal request: scene_id={goal_request.scene_id}")
        
        # 校验 scene_id
        if self._scene_id is not None and goal_request.scene_id != self._scene_id:
            self.get_logger().warn(
                f"scene_id mismatch: current={self._scene_id}, request={goal_request.scene_id}"
            )
            # 允许接受新的 scene_id (将重置状态)
        
        return GoalResponse.ACCEPT
    
    def _cancel_callback(self, goal_handle: ServerGoalHandle) -> CancelResponse:
        """处理取消请求"""
        self.get_logger().info("Received cancel request")
        self._cancel_requested = True
        self._stage_manager.request_cancel()
        return CancelResponse.ACCEPT
    
    async def _execute_strategy_task(
        self, 
        goal_handle: ServerGoalHandle
    ) -> StrategyTask.Result:
        """
        执行 StrategyTask
        
        根据文档 Action 接口逻辑:
        1. 获取 task_Type
        2. 调用对应模块 (grasp_Module/place_Module/grasp_place_Module)
        3. 执行 Stage 1-3
        4. 返回结果
        """
        self._current_goal_handle = goal_handle
        self._cancel_requested = False
        
        request = goal_handle.request
        
        # 更新 scene_id
        if self._scene_id is not None and request.scene_id != self._scene_id:
            # scene_id 变化，清空缓存
            self._stage_manager.reset()
        self._scene_id = request.scene_id
        
        self.get_logger().info(
            f"Executing task: scene_id={request.scene_id}, "
            f"task_type={request.task_type}, arm_num={request.arm_num}"
        )
        
        # 创建结果
        result = StrategyTask.Result()
        result.header = self._create_header()
        result.action_info = self._create_action_info(stage_id=0)
        result.action_comp = ActionComp(type=request.task_type, stage="EXECUTE", arm=request.arm_num)
        
        try:
            # 根据 task_type 调用模块
            task_type = request.task_type.upper()
            
            if task_type == "GRASP":
                module_result = await self._grasp_module(
                    request.grasp_targets,
                    request.arm_num,
                    request.scene_id
                )
            elif task_type == "PLACE":
                module_result = await self._place_module(
                    request.place_targets,
                    request.arm_num,
                    request.scene_id
                )
            elif task_type == "GRASP_PLACE":
                module_result = await self._grasp_place_module(
                    request.grasp_targets,
                    request.place_targets,
                    request.arm_num,
                    request.scene_id
                )
            else:
                module_result = {
                    'success': False,
                    'message': f"Unknown task_type: {task_type}"
                }
            
            # 设置结果
            result.task_module = f"{task_type.lower()}_Module"
            result.task_status = TaskStatus(
                process_time=module_result.get('process_time', 0.0),
                object_completed=module_result.get('completed', 0),
                objects_total=module_result.get('total', 0),
                status_msg="Completed" if module_result.get('success') else f"Error: {module_result.get('message', 'Unknown')}"
            )
            
            if module_result.get('success'):
                goal_handle.succeed()
            else:
                goal_handle.abort()
            
        except Exception as e:
            self.get_logger().error(f"Task execution error: {e}")
            result.task_status = TaskStatus(
                status_msg=f"Error: {str(e)}"
            )
            goal_handle.abort()
        
        finally:
            self._current_goal_handle = None
        
        return result
    
    # ==================== Task 模块实现 ====================
    
    async def _grasp_module(
        self,
        grasp_targets: List[GraspTarget],
        arm_num: str,
        scene_id: int
    ) -> Dict[str, Any]:
        """grasp_Module: 仅执行抓取 (预留)"""
        self.get_logger().warn("grasp_Module not fully implemented")
        return {'success': False, 'message': 'Not implemented'}
    
    async def _place_module(
        self,
        place_targets: List[PlaceTarget],
        arm_num: str,
        scene_id: int
    ) -> Dict[str, Any]:
        """place_Module: 仅执行放置 (预留)"""
        self.get_logger().warn("place_Module not fully implemented")
        return {'success': False, 'message': 'Not implemented'}
    
    async def _grasp_place_module(
        self,
        grasp_targets: List[GraspTarget],
        place_targets: List[PlaceTarget],
        arm_num: str,
        scene_id: int
    ) -> Dict[str, Any]:
        """
        grasp_place_Module: 执行抓取和放置
        
        根据文档 D.3:
        1. Stage 1: stage_pointsAllocation()
        2. Stage 2: stage_armsAllocation(armNum)
        3. Stage 3: stage_armReset()
        """
        import time
        start_time = time.time()
        
        # 重置计数器和 CSV 缓存
        self._total_objects_count = len(grasp_targets)  # 初始物体数量
        self._executed_objects_count = 0
        
        # [DEBUG] 打印收到的 grasp_targets 位置信息
        self.get_logger().info(f"[DEBUG] Received {len(grasp_targets)} grasp targets:")
        for i, gt in enumerate(grasp_targets):
            pos = gt.grasp_pose.grasp_pose_stamped.pose.position
            self.get_logger().info(f"  [{i}] id={gt.object_info.object_id}, "
                                   f"name={gt.object_info.object_class.name}, "
                                   f"pos=({pos.x:.3f}, {pos.y:.3f}, {pos.z:.3f})")
        
        # ==================== Stage 1 ====================
        self.get_logger().info("Starting Stage 1: Points Allocation")
        
        stage1_result = await self._stage_manager.stage_pointsAllocation(
            grasp_targets=grasp_targets,
            place_targets=place_targets,
            scene_id=scene_id,
            arm_num=arm_num,
            stage_id=1
        )
        
        if not stage1_result.success:
            return {
                'success': False,
                'message': stage1_result.message,
                'stage': 1
            }
        
        if self._cancel_requested:
            return {
                'success': False,
                'message': 'Cancelled after Stage 1',
                'stage': 1
            }
        
        # ==================== Stage 2 ====================
        self.get_logger().info("Starting Stage 2: Arms Allocation")
        
        stage2_result = await self._stage_manager.stage_armsAllocation(
            arm_num=arm_num,
            scene_id=scene_id,
            stage_id=2
        )
        
        if not stage2_result.success:
            # Stage 2 可能部分成功
            if stage2_result.status == StageStatus.CANCELLED:
                return {
                    'success': False,
                    'message': stage2_result.message,
                    'completed': stage2_result.data.get('completed', 0) if stage2_result.data else 0,
                    'total': stage2_result.data.get('total', 0) if stage2_result.data else 0,
                    'stage': 2
                }
        
        # ==================== Stage 3 ====================
        self.get_logger().info("Starting Stage 3: Arm Reset")
        
        stage3_result = await self._stage_manager.stage_armReset(stage_id=3)
        
        # 计算总时间
        elapsed_time = time.time() - start_time
        
        # 汇总结果
        completed = stage2_result.data.get('completed', 0) if stage2_result.data else 0
        total = stage2_result.data.get('total', 0) if stage2_result.data else 0
        
        # ==================== 导出 CSV ====================
        # 任务完成后导出 CSV (无论成功还是部分完成)
        if self._traj_saver.count() > 0 or self._ik_saver.count() > 0:
            self.get_logger().info(f"Exporting CSV: {completed}/{total} objects completed")
            traj_file = self._traj_saver.export_csv()
            ik_file = self._ik_saver.export_csv()
            if traj_file:
                self.get_logger().info(f"Trajectory CSV exported: {traj_file}")
            if ik_file:
                self.get_logger().info(f"IK CSV exported: {ik_file}")
        
        return {
            'success': True,
            'message': 'grasp_place_Module completed',
            'completed': completed,
            'total': total,
            'process_time': elapsed_time
        }
    
    # ==================== Action Client  ====================
    
    async def _plan_motion_async(
        self,
        targets: List[Any],
        arm: str,
        action_type: str,
        stage: str,
        scene_id: int,
        stage_id: int,
        arm_num: str = "single"  # V2.4: 添加 arm_num 参数 ("single" 或 "multi")
    ) -> Optional[List[Any]]:
        """调用 PlanMotion Action
        
        NOTE (2026-01-30): related_plan_info 参数已移除
        原因: grasp 轨迹终点 = grasp_offset = place 轨迹起点 (固定位置)
        
        Returns:
            - INIT 阶段: 返回 object_ik_sorted[] (IK 排序结果)
            - EVALUATE 阶段: 返回 plan_info[] (规划结果的 planINFO)
        """
        if not self._plan_motion_client.wait_for_server(timeout_sec=1.0):
            self.get_logger().error("PlanMotion server not available")
            return None
        
        # 构建 Goal
        goal = PlanMotion.Goal()
        goal.header = self._create_header()
        goal.action_info = self._create_action_info(stage_id)
        goal.action_comp = ActionComp(type=action_type.upper(), stage=stage.upper(), arm=arm)
        
        # V2.4: 设置 arm_num (决定 Executor 使用单臂还是双臂规划)
        goal.arm_num = arm_num
        
        # 转换 targets 到 PlanTarget[]
        goal.plan_target = self._convert_to_plan_targets(targets, action_type)
        
        # 发送 Goal
        self._op_id_counter += 1
        goal.action_info.op_id = self._op_id_counter
        
        # [DEBUG] 发布 PlanMotion Goal
        self._publish_plan_motion_goal_debug(goal, stage, arm)
        
        try:
            send_goal_future = self._plan_motion_client.send_goal_async(goal)
            goal_handle = await send_goal_future
            
            if not goal_handle.accepted:
                self.get_logger().warn("PlanMotion goal rejected")
                return None
            
            result_future = goal_handle.get_result_async()
            result = await result_future
            
            if result.result is None:
                return None
            
            # [DEBUG] 发布 PlanMotion Result
            self._publish_plan_motion_result_debug(result.result, stage, arm)
            
            # 根据 stage 返回不同的结果
            # - INIT: 返回 object_ik_sorted (用于 IK 排序)
            # - EVALUATE: 返回 plan_info (用于后续 ExecutionMotion)
            if stage.upper() == "INIT":
                # [CSV] 收集 IK 数据
                for ik_sorted in result.result.object_ik_sorted:
                    self._ik_saver.add_record(stage="INIT", ik_sorted=ik_sorted, arm=arm)
                
                # [CSV] 收集 plan_msg 数据 (INIT 阶段的快速规划信息)
                for plan_msg in result.result.plan_msg:
                    if plan_msg.success:
                        # 构造临时 plan_info 结构
                        class TempPlanInfo:
                            pass
                        temp_info = TempPlanInfo()
                        temp_info.object_info = plan_msg.object_info
                        temp_info.action_comp = plan_msg.action_comp
                        temp_info.traj_planner = plan_msg.traj_comp.traj_planner if hasattr(plan_msg, 'traj_comp') else ''
                        temp_info.plan_time = plan_msg.traj_comp.plan_time if hasattr(plan_msg, 'traj_comp') else 0.0
                        temp_info.traj_distance = plan_msg.traj_comp.traj_distance if hasattr(plan_msg, 'traj_comp') else 0.0
                        temp_info.traj_id = plan_msg.traj_id
                        self._traj_saver.add_record(stage="INIT", plan_info=temp_info, arm=arm)
                
                return result.result.object_ik_sorted
            else:  # EVALUATE
                # [CSV] 收集 plan_info 数据 (EVALUATE 阶段的精细规划信息)
                for plan_info in result.result.plan_info:
                    self._traj_saver.add_record(stage="EVALUATE", plan_info=plan_info, arm=arm)
                
                return result.result.plan_info
            
        except Exception as e:
            self.get_logger().error(f"PlanMotion error: {e}")
            return None
    
    def _publish_plan_motion_goal_debug(self, goal, stage: str, arm: str) -> None:
        """发布 PlanMotion Goal 的 Debug 信息"""
        try:
            debug_data = {
                "timestamp": self.get_clock().now().nanoseconds,
                "stage": stage,
                "arm": arm,
                "action_type": goal.action_comp.type,
                "target_count": len(goal.plan_target),
                "targets": [
                    {
                        "object_id": t.object_info.object_id if hasattr(t.object_info, 'object_id') else -1,
                        "pose_type": t.pose_type,
                        "action_type": t.action_type,
                        "pose_variant": t.pose_variant,
                        "arm": t.arm
                    }
                    for t in goal.plan_target[:10]  # 限制输出数量
                ]
            }
            msg = String()
            msg.data = json.dumps(debug_data, default=str)
            self._debug_plan_goal_pub.publish(msg)
        except Exception as e:
            self.get_logger().warn(f"Failed to publish plan goal debug: {e}")
    
    def _publish_plan_motion_result_debug(self, result, stage: str, arm: str) -> None:
        """发布 PlanMotion Result 的 Debug 信息"""
        try:
            debug_data = {
                "timestamp": self.get_clock().now().nanoseconds,
                "stage": stage,
                "arm": arm,
                "ik_sorted_count": len(result.object_ik_sorted) if hasattr(result, 'object_ik_sorted') else 0,
                "plan_msg_count": len(result.plan_msg) if hasattr(result, 'plan_msg') else 0,
                "plan_info_count": len(result.plan_info) if hasattr(result, 'plan_info') else 0,
            }
            if stage.upper() == "INIT" and result.object_ik_sorted:
                debug_data["ik_results"] = [
                    {
                        "object_id": ik.object_info.object_id if hasattr(ik.object_info, 'object_id') else -1,
                        "ik_success": ik.ik_success,
                        "sort_cost": ik.sort_cost,
                        "grasp_target_variant": ik.grasp_target_variant,
                        "grasp_offset_variant": ik.grasp_offset_variant
                    }
                    for ik in result.object_ik_sorted[:10]
                ]
            msg = String()
            msg.data = json.dumps(debug_data, default=str)
            self._debug_plan_result_pub.publish(msg)
        except Exception as e:
            self.get_logger().warn(f"Failed to publish plan result debug: {e}")
    
    def _publish_execution_goal_debug(self, goal, arm: str) -> None:
        """发布 ExecutionMotion Goal 的 Debug 信息"""
        try:
            debug_data = {
                "timestamp": self.get_clock().now().nanoseconds,
                "arm": arm,
                "plan_info_a": {
                    "object_id": goal.plan_info_a.object_info.object_id if goal.plan_info_a.object_info else -1,
                    "traj_id": goal.plan_info_a.traj_id if hasattr(goal.plan_info_a, 'traj_id') else -1,
                    "arm": goal.plan_info_a.action_comp.arm if hasattr(goal.plan_info_a, 'action_comp') else ""
                } if goal.plan_info_a else None,
                "plan_info_b": {
                    "object_id": goal.plan_info_b.object_info.object_id if goal.plan_info_b.object_info else -1,
                    "traj_id": goal.plan_info_b.traj_id if hasattr(goal.plan_info_b, 'traj_id') else -1,
                    "arm": goal.plan_info_b.action_comp.arm if hasattr(goal.plan_info_b, 'action_comp') else ""
                } if goal.plan_info_b else None
            }
            msg = String()
            msg.data = json.dumps(debug_data, default=str)
            self._debug_exec_goal_pub.publish(msg)
        except Exception as e:
            self.get_logger().warn(f"Failed to publish execution goal debug: {e}")
    
    def _publish_execution_result_debug(self, result, arm: str) -> None:
        """发布 ExecutionMotion Result 的 Debug 信息"""
        try:
            debug_data = {
                "timestamp": self.get_clock().now().nanoseconds,
                "arm": arm,
                "success_a": result.execute_msg_a.success if hasattr(result, 'execute_msg_a') else False,
                "success_b": result.execute_msg_b.success if hasattr(result, 'execute_msg_b') else False,
                "execute_msg_a": result.execute_msg_a.msg if hasattr(result.execute_msg_a, 'msg') else "",
                "execute_msg_b": result.execute_msg_b.msg if hasattr(result.execute_msg_b, 'msg') else ""
            }
            msg = String()
            msg.data = json.dumps(debug_data, default=str)
            self._debug_exec_result_pub.publish(msg)
        except Exception as e:
            self.get_logger().warn(f"Failed to publish execution result debug: {e}")
    
    async def _execute_motion_async(
        self,
        arm: str,
        plan_info_left: Optional[Any] = None,
        plan_info_right: Optional[Any] = None
    ) -> Dict[str, Any]:
        """
        调用 ExecutionMotion Action
        
        关键理解 (2026-02-05 修正):
        - Executor 单臂模式 (arm_num=single) 始终使用 plan_info_a
        - 单臂 LEFT:  plan_info_a = planINFO, plan_info_b = empty
        - 单臂 RIGHT: plan_info_a = planINFO, plan_info_b = empty (同样用 A!)
        - 双臂 DUAL:  plan_info_a = 左臂, plan_info_b = 右臂
        
        Executor 收到后:
        1. 根据 planINFO 中的 object_id 从 traj_Holder 提取 grasp + place 轨迹
        2. 按时序融合成完整轨迹
        3. 调用对应的 ArmAction (Left/Right/Dual)
        
        Args:
            arm: "LEFT" / "RIGHT" / "DUAL"
            plan_info_left: 左臂物体的 planINFO (包含 object_id, traj_id 等)
            plan_info_right: 右臂物体的 planINFO
            
        Returns:
            dict with 'success', 'success_left', 'success_right' keys
        """
        if not self._execution_motion_client.wait_for_server(timeout_sec=1.0):
            self.get_logger().error("ExecutionMotion server not available")
            return {'success': False, 'success_left': False, 'success_right': False}
        
        # 构建 Goal
        goal = ExecutionMotion.Goal()
        
        # 设置 arm_num 字段 (V2.4 必填)
        if arm.upper() in ("LEFT", "RIGHT"):
            goal.arm_num = "single"
        else:
            goal.arm_num = "multi"
        
        # 单臂模式: 始终用 plan_info_a (Executor 期望)
        # 双臂模式: plan_info_a = LEFT, plan_info_b = RIGHT
        if arm.upper() in ("LEFT", "RIGHT"):
            # 单臂模式: 无论 LEFT 还是 RIGHT，都放到 plan_info_a
            single_plan_info = plan_info_left if plan_info_left else plan_info_right
            if single_plan_info:
                goal.header_a = self._create_header()
                goal.plan_info_a = self._to_plan_one_info(single_plan_info)
            else:
                goal.header_a = Header()
                goal.plan_info_a = PlanOneInfo()
            goal.header_b = Header()
            goal.plan_info_b = PlanOneInfo()
        else:
            # 双臂模式: A = LEFT, B = RIGHT
            if plan_info_left:
                goal.header_a = self._create_header()
                goal.plan_info_a = self._to_plan_one_info(plan_info_left)
            else:
                goal.header_a = Header()
                goal.plan_info_a = PlanOneInfo()
            
            if plan_info_right:
                goal.header_b = self._create_header()
                goal.plan_info_b = self._to_plan_one_info(plan_info_right)
            else:
                goal.header_b = Header()
                goal.plan_info_b = PlanOneInfo()
        
        # Debug: 发布 ExecutionMotion Goal
        self._publish_execution_goal_debug(goal, arm)
        
        try:
            send_goal_future = self._execution_motion_client.send_goal_async(goal)
            goal_handle = await send_goal_future
            
            if not goal_handle.accepted:
                self.get_logger().warn("ExecutionMotion goal rejected")
                return {'success': False, 'success_left': False, 'success_right': False}
            
            result_future = goal_handle.get_result_async()
            result = await result_future
            
            if result.result:
                # Debug: 发布 ExecutionMotion Result
                self._publish_execution_result_debug(result.result, arm)
                
                success_a = result.result.execute_msg_a.success
                success_b = result.result.execute_msg_b.success
                
                # 记录执行结果到 CSV
                if plan_info_left:
                    self._traj_saver.add_record(
                        stage="EXECUTE",
                        plan_info=plan_info_left,
                        arm="LEFT",
                        success=success_a
                    )
                if plan_info_right:
                    self._traj_saver.add_record(
                        stage="EXECUTE",
                        plan_info=plan_info_right,
                        arm="RIGHT",
                        success=success_b
                    )
                
                # 更新执行计数 (用于进度追踪，CSV 在模块完成时统一导出)
                if success_a:
                    self._executed_objects_count += 1
                if success_b:
                    self._executed_objects_count += 1
                
                return {
                    'success': success_a or success_b,  # 至少一个成功
                    'success_left': success_a,
                    'success_right': success_b
                }
            
            return {'success': False, 'success_left': False, 'success_right': False}
            
        except Exception as e:
            self.get_logger().error(f"ExecutionMotion error: {e}")
            return {'success': False, 'success_left': False, 'success_right': False}
    
    async def _back_to_gp_async(self) -> Dict[str, Any]:
        """调用 Back2GPState Service"""
        if not self._back_to_gp_client.wait_for_service(timeout_sec=1.0):
            self.get_logger().error("Back2GPState service not available")
            return {'success': False, 'message': 'Service not available'}
        
        try:
            request = Back2GPState.Request()
            response = await self._back_to_gp_client.call_async(request)
            return {
                'success': response.success,
                'message': response.message
            }
        except Exception as e:
            self.get_logger().error(f"Back2GPState error: {e}")
            return {'success': False, 'message': str(e)}
    
    async def _check_arm_states_async(self) -> bool:
        """检查手臂状态是否 Ready"""
        if self._arm_states is None:
            self.get_logger().warn("No arm states received yet")
            return True  # 假设 Ready
        
        # 检查状态 (简化实现)
        return True
    
    async def _send_feedback_async(
        self,
        stage_id: int,
        message: str,
        completed: int = 0,
        total: int = 0
    ) -> None:
        """发送 Feedback"""
        if self._current_goal_handle is None:
            return
        
        feedback = StrategyTask.Feedback()
        feedback.header = self._create_header()
        feedback.action_info = self._create_action_info(stage_id)
        feedback.action_comp = ActionComp(
            type="GRASP_PLACE",
            stage="EXECUTE",
            arm="DUAL"
        )
        feedback.task_module = "grasp_place_Module"
        feedback.task_status = TaskStatus(
            process_time=0.0,
            object_completed=completed,
            objects_total=total,
            status_msg=message
        )
        
        self._current_goal_handle.publish_feedback(feedback)
    
    # ==================== 辅助方法 ====================
    
    def _arm_states_callback(self, msg: ArmStates) -> None:
        """ArmStates Topic 回调"""
        self._arm_states = msg
    
    def _create_header(self) -> Header:
        """创建 Header"""
        header = Header()
        header.stamp = self.get_clock().now().to_msg()
        header.frame_id = "torso_link"
        return header
    
    def _create_action_info(self, stage_id: int) -> ActionInfo:
        """创建 ActionInfo"""
        return ActionInfo(
            scene_id=self._scene_id or 0,
            stage_id=stage_id,
            op_id=self._op_id_counter
        )
    
    def _convert_to_plan_targets(
        self,
        targets: List[Any],
        action_type: str
    ) -> List[PlanTarget]:
        """转换为 PlanTarget[]
        
        支持三种输入格式:
        1. Stage 1 INIT 格式: {'item': ..., 'pose_type': ..., 'action_type': ..., 'pose_variant': ...}
        2. Stage 2 EVALUATE 格式: {'grasp_item': ..., 'place_item': ..., 'arm': ..., 'object_id': ...}
        3. 简单格式: GraspTargetItem/PlaceTargetItem 对象列表
        
        格式1 用于 Stage 1 的 Zone 批量发送 (IK 排序)
        格式2 用于 Stage 2 的抓放执行规划 (grasp + place 一起发送)
        """
        plan_targets = []
        
        for target in targets:
            # ============== 格式2: Stage 2 EVALUATE 格式 ==============
            # 检查是否为 Stage 2 EVALUATE 格式 (grasp_item + place_item)
            if isinstance(target, dict) and 'grasp_item' in target:
                grasp_item = target['grasp_item']
                place_item = target['place_item']
                arm = target.get('arm', 'LEFT')
                object_id = target.get('object_id', -1)
                
                # 创建 grasp PlanTarget
                grasp_plan = PlanTarget()
                if hasattr(grasp_item, 'object_info'):
                    grasp_plan.object_info = grasp_item.object_info
                elif hasattr(grasp_item, 'object_INFO'):
                    grasp_plan.object_info = grasp_item.object_INFO
                else:
                    grasp_plan.object_info = ObjectInfo()
                
                if hasattr(grasp_item, 'get_pose_stamped'):
                    grasp_plan.object_pose = grasp_item.get_pose_stamped()
                elif hasattr(grasp_item, 'grasp_pose'):
                    grasp_plan.object_pose = grasp_item.grasp_pose.grasp_pose_stamped
                
                grasp_plan.pose_type = 'target'
                grasp_plan.action_type = 'grasp'
                grasp_plan.pose_variant = getattr(grasp_item, 'source', 'original')
                grasp_plan.h_offset_enable = True
                grasp_plan.h_offset_distance = self.get_parameter('h_offset_grasp').value
                grasp_plan.arm = arm
                
                plan_targets.append(grasp_plan)
                
                # 创建 place PlanTarget
                place_plan = PlanTarget()
                if hasattr(place_item, 'object_info'):
                    place_plan.object_info = place_item.object_info
                elif hasattr(place_item, 'object_INFO'):
                    place_plan.object_info = place_item.object_INFO
                else:
                    place_plan.object_info = ObjectInfo()
                
                if hasattr(place_item, 'get_pose_stamped'):
                    place_plan.object_pose = place_item.get_pose_stamped()
                elif hasattr(place_item, 'place_pose'):
                    place_plan.object_pose = place_item.place_pose.place_pose_stamped
                
                place_plan.pose_type = 'target'
                place_plan.action_type = 'place'
                place_plan.pose_variant = getattr(place_item, 'source', 'original')  # V3.5: place 也支持 symmetric
                place_plan.h_offset_enable = True
                place_plan.h_offset_distance = self.get_parameter('h_offset_place').value
                place_plan.arm = arm
                
                plan_targets.append(place_plan)
                continue
            
            plan_target = PlanTarget()
            
            # ============== 格式1: Stage 1 INIT 格式 ==============
            # 检查是否为完整格式 (dict with 'item' key)
            if isinstance(target, dict) and 'item' in target:
                item = target['item']
                pose_type = target.get('pose_type', 'target')
                item_action_type = target.get('action_type', 'grasp')
                pose_variant = target.get('pose_variant', 'original')
                
                # 提取 object_info
                if hasattr(item, 'object_INFO'):
                    plan_target.object_info = item.object_INFO
                elif hasattr(item, 'object_info'):
                    plan_target.object_info = item.object_info
                else:
                    plan_target.object_info = ObjectInfo()
                
                # 提取 pose
                if hasattr(item, 'get_pose_stamped'):
                    plan_target.object_pose = item.get_pose_stamped()
                elif hasattr(item, 'grasp_pose') and item_action_type.lower() == 'grasp':
                    plan_target.object_pose = item.grasp_pose.grasp_pose_stamped
                elif hasattr(item, 'place_pose') and item_action_type.lower() == 'place':
                    plan_target.object_pose = item.place_pose.place_pose_stamped
                
                # 设置 PlanTarget 的类型标识
                plan_target.pose_type = pose_type
                plan_target.action_type = item_action_type
                plan_target.pose_variant = pose_variant
                
                # h_offset — V4.0: always enable so C++ can read approach distance
                plan_target.h_offset_enable = True
                if item_action_type.lower() == 'grasp':
                    plan_target.h_offset_distance = self.get_parameter('h_offset_grasp').value
                else:
                    plan_target.h_offset_distance = self.get_parameter('h_offset_place').value
                    
            else:
                # 简单格式 (兼容原有逻辑)
                # 提取 object_info
                if hasattr(target, 'object_INFO'):
                    plan_target.object_info = target.object_INFO
                elif hasattr(target, 'object_info'):
                    plan_target.object_info = target.object_info
                else:
                    plan_target.object_info = ObjectInfo()
                
                # 提取 pose
                if action_type.lower() == "grasp" or action_type.lower() == "both":
                    if hasattr(target, 'get_pose_stamped'):
                        plan_target.object_pose = target.get_pose_stamped()
                    elif hasattr(target, 'grasp_pose'):
                        plan_target.object_pose = target.grasp_pose.grasp_pose_stamped
                else:  # place
                    if hasattr(target, 'get_pose_stamped'):
                        plan_target.object_pose = target.get_pose_stamped()
                    elif hasattr(target, 'place_pose'):
                        plan_target.object_pose = target.place_pose.place_pose_stamped
                
                # 设置默认类型标识
                plan_target.pose_type = 'target'
                plan_target.action_type = action_type.lower() if action_type.lower() != 'both' else 'grasp'
                plan_target.pose_variant = getattr(target, 'source', 'original')
                
                # h_offset (Dynamic Config)
                plan_target.h_offset_enable = True
                if action_type.lower() == "grasp" or action_type.lower() == "both":
                    plan_target.h_offset_distance = self.get_parameter('h_offset_grasp').value
                else:
                    plan_target.h_offset_distance = self.get_parameter('h_offset_place').value
            
            plan_targets.append(plan_target)
        
        return plan_targets
    
    def _to_plan_one_info(self, data: Any) -> PlanOneInfo:
        """转换为 PlanOneInfo"""
        if isinstance(data, PlanOneInfo):
            return data
        
        info = PlanOneInfo()
        if hasattr(data, 'object_info'):
            info.object_info = data.object_info
        if hasattr(data, 'action_info'):
            info.action_info = data.action_info
        if hasattr(data, 'action_comp'):
            info.action_comp = data.action_comp
        if hasattr(data, 'traj_id'):
            info.traj_id = data.traj_id
        
        return info
    
    # ==================== Debug 发布方法 ====================
    
    def _publish_debug_data(self, event: str, data: Dict[str, Any]) -> None:
        """
        发布精简调试数据到 /task_debug Topic
        
        用于轻量级事件通知，适合实时监控
        
        Args:
            event: 事件名称 (如 "stage1_complete", "execute_object_result" 等)
            data: 精简数据字典 (不包含完整 pose 列表)
        """
        self._debug_manager.publish_event(event, data)
    
    def _publish_bulk_data(self, event: str, data: Dict[str, Any]) -> None:
        """
        发布大数据到 /task_debug/bulk_data Topic
        
        用于包含 gTi[], workzone 完整 pose 等大量数据，适合离线分析
        
        Args:
            event: 事件名称 (如 "handlePTS_complete", "assignedPTS_complete" 等)
            data: 完整数据字典 (包含所有 pose 信息)
        """
        self._debug_manager.publish_bulk_data(event, data)


def main(args=None) -> None:
    rclpy.init(args=args)
    
    node = G1StrategyTask()
    
    # 使用多线程执行器
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == "__main__":
    main()

