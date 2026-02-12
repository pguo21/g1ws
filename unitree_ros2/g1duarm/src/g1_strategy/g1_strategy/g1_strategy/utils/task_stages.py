"""
g1_strategy.utils.task_stages
=============================

Task 层 Stage 函数模块

根据架构设计文档定义 (高层-任务决策层g1_strategy_task.md V1.6 C.1, C.2, C.3):
- Stage 1: stage_pointsAllocation() - 抓放点分区
- Stage 2: stage_armsAllocation(armNum) - 双臂执行作业
- Stage 3: stage_armReset() - 双臂回到指定位置

Stage 切换逻辑:
1. Stage 1: 点分配和 IK 排序
2. Stage 2: 根据 armNum 执行 armSingle() 或 armDual()
3. Stage 3: 双臂复位

注意: 这些函数设计为协程 (async)，需要在节点中调用
"""

from typing import Dict, List, Any, Optional, Tuple, Callable, Awaitable
from dataclasses import dataclass
from enum import Enum
import asyncio

from .target_lists import TargetListManager, HOffset
from .work_zone import WorkZoneManager, ZoneType, get_work_zone_manager
from .task_functions import handlePTS, assignedPTS, reorder_by_ik_cost


class StageStatus(Enum):
    """Stage 执行状态"""
    NOT_STARTED = "not_started"
    IN_PROGRESS = "in_progress"
    COMPLETED = "completed"
    ERROR = "error"
    CANCELLED = "cancelled"


@dataclass
class StageResult:
    """Stage 执行结果"""
    success: bool
    status: StageStatus
    message: str
    data: Optional[Dict] = None


class TaskStageManager:
    """
    Task Stage 管理器
    
    管理三个 Stage 的执行流程:
    - Stage 1: 点分配
    - Stage 2: 双臂作业
    - Stage 3: 复位
    
    提供回调接口用于与 ROS Action 交互
    """
    
    def __init__(
        self,
        h_offset: Optional[HOffset] = None,
        work_zone_manager: Optional[WorkZoneManager] = None
    ):
        self.h_offset = h_offset or HOffset()
        self.wz_manager = work_zone_manager or get_work_zone_manager()
        self.target_manager: Optional[TargetListManager] = None
        
        # Stage 状态
        self.current_stage: int = 0
        self.stage_status: Dict[int, StageStatus] = {
            1: StageStatus.NOT_STARTED,
            2: StageStatus.NOT_STARTED,
            3: StageStatus.NOT_STARTED
        }
        
        # 取消标志
        self._cancel_requested: bool = False
        
        # 回调函数 (由节点设置)
        self._plan_motion_callback: Optional[Callable] = None
        self._execute_motion_callback: Optional[Callable] = None
        self._back_to_gp_callback: Optional[Callable] = None
        self._check_arm_states_callback: Optional[Callable] = None
        self._feedback_callback: Optional[Callable] = None
        self._debug_publish_callback: Optional[Callable] = None  # 精简事件发布
        self._bulk_data_publish_callback: Optional[Callable] = None  # 大数据发布
    
    def set_callbacks(
        self,
        plan_motion: Optional[Callable] = None,
        execute_motion: Optional[Callable] = None,
        back_to_gp: Optional[Callable] = None,
        check_arm_states: Optional[Callable] = None,
        feedback: Optional[Callable] = None,
        debug_publish: Optional[Callable] = None,
        bulk_data_publish: Optional[Callable] = None
    ) -> None:
        """设置回调函数"""
        if plan_motion:
            self._plan_motion_callback = plan_motion
        if execute_motion:
            self._execute_motion_callback = execute_motion
        if back_to_gp:
            self._back_to_gp_callback = back_to_gp
        if check_arm_states:
            self._check_arm_states_callback = check_arm_states
        if feedback:
            self._feedback_callback = feedback
        if debug_publish:
            self._debug_publish_callback = debug_publish
        if bulk_data_publish:
            self._bulk_data_publish_callback = bulk_data_publish
    
    def _normalize_arm_num(self, arm_num: str) -> str:
        """
        将 arm_num 转换为 Executor 期望的格式
        
        Interface/Task 内部使用: "ONE" / "MULTI" (大写)
        Executor 期望: "single" / "multi" (小写)
        """
        upper = arm_num.upper()
        if upper == "ONE" or upper == "SINGLE":
            return "single"
        elif upper == "MULTI":
            return "multi"
        return arm_num.lower()  # 其他情况转小写
    
    def _publish_debug(self, event: str, data: Dict[str, Any]) -> None:
        """发布精简调试数据到 task_debug topic"""
        if self._debug_publish_callback:
            self._debug_publish_callback(event, data)
    
    def _publish_bulk_data(self, event: str, data: Dict[str, Any]) -> None:
        """发布大数据到 task_debug/bulk_data topic"""
        if self._bulk_data_publish_callback:
            self._bulk_data_publish_callback(event, data)
    
    def _pose_to_dict(self, pose_stamped) -> Dict[str, Any]:
        """将 PoseStamped 转换为字典 (仅用于 Debug 日志输出，不影响实际数据)"""
        try:
            if pose_stamped and hasattr(pose_stamped, 'pose'):
                pos = pose_stamped.pose.position
                ori = pose_stamped.pose.orientation
                return {
                    "x": pos.x,
                    "y": pos.y,
                    "z": pos.z,
                    "qx": ori.x,
                    "qy": ori.y,
                    "qz": ori.z,
                    "qw": ori.w
                }
        except Exception:
            pass
        return {}
    
    def _get_object_name(self, item) -> str:
        """安全获取物体名称
        
        item.object_info 可能是:
        - dict: {'object_id': ..., 'name': ..., 'type': ...}
        - ROS ObjectInfo 消息: object_id, object_class.name, object_class.type
        """
        try:
            # 统一使用 object_info 属性名
            obj_info = getattr(item, 'object_info', None)
            if obj_info is None:
                return ''
            
            # dict 格式
            if isinstance(obj_info, dict):
                return obj_info.get('name', '') or ''
            
            # ROS ObjectInfo 消息格式
            if hasattr(obj_info, 'object_class'):
                obj_class = obj_info.object_class
                if hasattr(obj_class, 'name'):
                    return obj_class.name or ''
            
        except Exception:
            pass
        return ''
    
    def _get_object_type(self, item) -> str:
        """安全获取物体类型"""
        try:
            obj_info = getattr(item, 'object_info', None)
            if obj_info is None:
                return ''
            
            if isinstance(obj_info, dict):
                return obj_info.get('type', '') or ''
            
            if hasattr(obj_info, 'object_class'):
                obj_class = obj_info.object_class
                if hasattr(obj_class, 'type'):
                    return obj_class.type or ''
            
        except Exception:
            pass
        return ''
    
    def _zone_to_dict(self, zone_data) -> Dict[str, Any]:
        """将 ZoneData 转换为字典"""
        try:
            return {
                "glist_target_count": len(zone_data.glist_target),
                "plist_target_count": len(zone_data.plist_target),
                "glist_items": [
                    {
                        "object_id": item.get_object_id(),
                        "name": self._get_object_name(item),
                        "type": self._get_object_type(item),
                        "confidence": getattr(item, 'confidence', 0),
                        "source": getattr(item, 'source', 'unknown'),
                        "position": self._pose_to_dict(item.get_pose_stamped())
                    } for item in zone_data.glist_target
                ],
                "plist_items": [
                    {
                        "object_id": item.get_object_id(),
                        "name": self._get_object_name(item),
                        "type": self._get_object_type(item),
                        "position": self._pose_to_dict(item.get_pose_stamped())
                    } for item in zone_data.plist_target
                ]
            }
        except Exception as e:
            return {"error": str(e)}
    
    def _ik_result_to_dict(self, ik_result) -> Dict[str, Any]:
        """将 IK 排序结果转换为字典 (V4.0: 使用 grasp/place 专用字段)"""
        try:
            return {
                "object_id": ik_result.object_info.object_id if hasattr(ik_result, 'object_info') else -1,
                "ik_success": getattr(ik_result, 'ik_success', False),
                "q_sol_id": getattr(ik_result, 'q_sol_id', -1),
                "grasp_total_cost": getattr(ik_result, 'grasp_total_cost', 0.0),
                "place_total_cost": getattr(ik_result, 'place_total_cost', 0.0),
                "sort_cost": getattr(ik_result, 'sort_cost', 0.0),
                "arm": getattr(ik_result.action_comp, 'arm', '') if hasattr(ik_result, 'action_comp') else ''
            }
        except Exception as e:
            return {"error": str(e)}
    
    def request_cancel(self) -> None:
        """请求取消当前操作"""
        self._cancel_requested = True
    
    def reset(self) -> None:
        """重置 Stage 管理器"""
        self.current_stage = 0
        self._cancel_requested = False
        for stage_id in self.stage_status:
            self.stage_status[stage_id] = StageStatus.NOT_STARTED
        if self.target_manager:
            self.target_manager.clear_all()
        self.wz_manager.clear_all()
    
    # ==================== Stage 1: 抓放点分区 ====================
    
    async def stage_pointsAllocation(
        self,
        grasp_targets: List[Any],
        place_targets: List[Any],
        scene_id: int,
        arm_num: str = "ONE",
        stage_id: int = 1
    ) -> StageResult:
        """
        Stage 1: 抓放点分区
        
        根据文档 C.1:
        1. 检查手臂状态，确认都处于 Ready
        2. 调用 handlePTS() 和 assignedPTS() 分配点
        3. 调用 PlanMotion.action init 进行 IK 排序
        4. 根据 IK cost 重新排序 workZone
        
        SHARED/SWITCH zone 处理差异:
        - arm_num == "ONE": 成功物体移动到 L/R zone (Stage 2 只处理 L/R)
        - arm_num == "MULTI": 成功物体保留在原 zone (Stage 2 两阶段执行)
        
        Args:
            grasp_targets: GraspTarget[] 来自 Interface
            place_targets: PlaceTarget[] 来自 Interface
            scene_id: 场景 ID
            arm_num: "ONE" (single arm) 或 "MULTI" (dual arm)
            stage_id: Stage ID (默认 1)
            
        Returns:
            StageResult
        """
        self.current_stage = 1
        self.stage_status[1] = StageStatus.IN_PROGRESS
        
        try:
            # 1. 检查手臂状态
            if self._check_arm_states_callback:
                arm_ready = await self._check_arm_states_callback()
                if not arm_ready:
                    return StageResult(
                        success=False,
                        status=StageStatus.ERROR,
                        message="Arms not ready"
                    )
            
            # 2. 第一次排序: 调用 handlePTS() 和 assignedPTS()
            self.target_manager, handle_status = handlePTS(
                grasp_targets, 
                place_targets, 
                self.h_offset
            )
            
            if handle_status.startswith("ERROR"):
                return StageResult(
                    success=False,
                    status=StageStatus.ERROR,
                    message=handle_status
                )
            
            # [DEBUG] 发布 handlePTS 结果 - 精简版 (task_debug)
            self._publish_debug("handlePTS_complete", {
                "status": handle_status,
                "glist_counts": {
                    "gTi": len(self.target_manager.glist.gTi),
                    "gTSys": len(self.target_manager.glist.gTSys),
                    "gTall": len(self.target_manager.glist.gTall),
                },
                "plist_counts": {
                    "target": len(self.target_manager.plist.target),
                    "offset": len(self.target_manager.plist.offset),
                }
            })
            
            # [DEBUG] 发布 handlePTS 结果 - 完整版 (task_debug/bulk_data)
            self._publish_bulk_data("handlePTS_complete", {
                "status": handle_status,
                "glist": {
                    "gTi_count": len(self.target_manager.glist.gTi),
                    "gTSys_count": len(self.target_manager.glist.gTSys),
                    "gTall_count": len(self.target_manager.glist.gTall),
                    "gTi_items": [
                        {
                            "object_id": item.get_object_id(),
                            "name": self._get_object_name(item),
                            "type": self._get_object_type(item),
                            "confidence": item.confidence,
                            "source": "user_input",
                            "position": self._pose_to_dict(item.get_pose_stamped())
                        } for item in self.target_manager.glist.gTi
                    ],
                    "gTSys_items": [
                        {
                            "object_id": item.get_object_id(),
                            "name": self._get_object_name(item),
                            "type": self._get_object_type(item),
                            "confidence": item.confidence if hasattr(item, 'confidence') else 0.0,
                            "source": "system_generated",
                            "position": self._pose_to_dict(item.get_pose_stamped())
                        } for item in self.target_manager.glist.gTSys
                    ],
                    "gTall_items": [
                        {
                            "object_id": item.get_object_id(),
                            "name": self._get_object_name(item),
                            "type": self._get_object_type(item),
                            "confidence": item.confidence if hasattr(item, 'confidence') else 0.0,
                            "source": getattr(item, 'source', 'unknown'),
                            "position": self._pose_to_dict(item.get_pose_stamped())
                        } for item in self.target_manager.glist.gTall
                    ]
                },
                "plist": {
                    "target_count": len(self.target_manager.plist.target),
                    "offset_count": len(self.target_manager.plist.offset),
                    "target_items": [
                        {
                            "object_id": item.get_object_id(),
                            "name": self._get_object_name(item),
                            "type": self._get_object_type(item),
                            "confidence": item.confidence if hasattr(item, 'confidence') else 1.0,
                            "source": getattr(item, 'source', 'original'),
                            "position": self._pose_to_dict(item.get_pose_stamped())
                        } for item in self.target_manager.plist.target
                    ],
                    "offset_items": [
                        {
                            "object_id": item.get_object_id(),
                            "name": self._get_object_name(item),
                            "type": self._get_object_type(item),
                            "position": self._pose_to_dict(item.get_pose_stamped())
                        } for item in self.target_manager.plist.offset
                    ]
                }
            })
            
            self.wz_manager, assign_status = assignedPTS(
                self.target_manager, 
                self.wz_manager
            )
            
            if assign_status.startswith("ERROR"):
                return StageResult(
                    success=False,
                    status=StageStatus.ERROR,
                    message=assign_status
                )
            
            # [DEBUG] 发布 assignedPTS 结果 - 精简版 (task_debug)
            self._publish_debug("assignedPTS_complete", {
                "status": assign_status,
                "zone_summary": self.wz_manager.get_zone_summary(),
            })
            
            # [DEBUG] 发布 assignedPTS 结果 - 完整版 (task_debug/bulk_data)
            self._publish_bulk_data("assignedPTS_complete", {
                "status": assign_status,
                "zone_summary": self.wz_manager.get_zone_summary(),
                "zones": {
                    "left": self._zone_to_dict(self.wz_manager.left()),
                    "right": self._zone_to_dict(self.wz_manager.right()),
                    "shared": self._zone_to_dict(self.wz_manager.shared()),
                    "switch": self._zone_to_dict(self.wz_manager.switch()),
                    "out_of_boundary": self._zone_to_dict(self.wz_manager.out_of_boundary()),
                }
            })
            
            # 发送进度反馈
            if self._feedback_callback:
                await self._feedback_callback(
                    stage_id=stage_id,
                    message="First allocation completed"
                )
            
            # [取消检查点]
            if self._cancel_requested:
                self.stage_status[1] = StageStatus.CANCELLED
                return StageResult(
                    success=False,
                    status=StageStatus.CANCELLED,
                    message="Cancelled after first allocation"
                )
            
            # 3. 第二次排序: 调用 PlanMotion init 获取 IK 排序
            # 根据文档 C.1 和 PlanTarget.msg:
            # 每个 Zone 发送一次 PlanMotion INIT (type=BOTH)，包含:
            #   Block 1: Grasp Target Poses (glist_target: original + symmetric 已融合)
            #   Block 2: Grasp Offset Poses (glist_offset: original + symmetric 已融合)
            #   Block 3: Place Target Poses (plist_target)
            #   Block 4: Place Offset Poses (plist_offset)
            # 流程: Zone LEFT → Zone RIGHT → Zone SHARED
            if self._plan_motion_callback:
                # ============================================================
                # Stage 1 IK 求解流程:
                # 1. LEFT zone: 用 LEFT arm 求解，失败的物体移到 SWITCH
                # 2. RIGHT zone: 用 RIGHT arm 求解，失败的物体移到 SWITCH
                # 3. SHARED zone: 左右臂都求解，选最优 arm，都失败移到 OOB
                # 4. SWITCH zone: 左右臂都求解，选最优 arm，都失败移到 OOB
                # ============================================================
                
                # Step 1: 处理 LEFT zone
                await self._process_lr_zone_ik(
                    zone_type=ZoneType.LEFT,
                    arm="LEFT",
                    scene_id=scene_id,
                    stage_id=stage_id,
                    arm_num=arm_num  # V2.4: 传递 arm_num
                )
                
                # [取消检查点]
                if self._cancel_requested:
                    self.stage_status[1] = StageStatus.CANCELLED
                    return StageResult(
                        success=False,
                        status=StageStatus.CANCELLED,
                        message="Cancelled after LEFT zone IK"
                    )
                
                # Step 2: 处理 RIGHT zone
                await self._process_lr_zone_ik(
                    zone_type=ZoneType.RIGHT,
                    arm="RIGHT",
                    scene_id=scene_id,
                    stage_id=stage_id,
                    arm_num=arm_num  # V2.4: 传递 arm_num
                )
                
                # [取消检查点]
                if self._cancel_requested:
                    self.stage_status[1] = StageStatus.CANCELLED
                    return StageResult(
                        success=False,
                        status=StageStatus.CANCELLED,
                        message="Cancelled after RIGHT zone IK"
                    )
                
                # Step 3: 处理 SHARED zone (左右臂都试)
                await self._process_dual_arm_zone_ik(
                    zone_type=ZoneType.SHARED,
                    scene_id=scene_id,
                    stage_id=stage_id,
                    arm_num=arm_num
                )
                
                # Step 4: 处理 SWITCH zone (左右臂都试)
                await self._process_dual_arm_zone_ik(
                    zone_type=ZoneType.SWITCH,
                    scene_id=scene_id,
                    stage_id=stage_id,
                    arm_num=arm_num
                )
            else:
                # [警告] PlanMotion 回调未设置，跳过 IK 排序
                self._publish_debug("stage1_warning", {
                    "warning": "plan_motion_callback not set, skipping IK sorting",
                    "impact": "Stage 2 may fail due to unsorted zones"
                })
            
            # [DEBUG] 发布 Stage 1 完成后的最终状态 (详细数据)
            self._publish_debug("stage1_complete", {
                "arm_num": arm_num,
                "zone_summary": self.wz_manager.get_zone_summary(),
                "zones": {
                    "left": self._zone_to_dict(self.wz_manager.left()),
                    "right": self._zone_to_dict(self.wz_manager.right()),
                    "shared": self._zone_to_dict(self.wz_manager.shared()),
                    "switch": self._zone_to_dict(self.wz_manager.switch()),
                    "out_of_boundary": self._zone_to_dict(self.wz_manager.out_of_boundary()),
                    "double_check": self._zone_to_dict(self.wz_manager.double_check()),
                },
                "statistics": {
                    "total_grasp_targets": self.target_manager.glist.get_count(),
                    "total_place_targets": self.target_manager.plist.get_count(),
                    "symmetric_generated": len(self.target_manager.glist.gTSys),
                    "offset_generated": len(self.target_manager.glist.gOall)
                }
            })
            
            # 完成
            self.stage_status[1] = StageStatus.COMPLETED
            
            return StageResult(
                success=True,
                status=StageStatus.COMPLETED,
                message="Stage 1 completed",
                data={
                    "zone_summary": self.wz_manager.get_zone_summary(),
                    "target_summary": self.target_manager.get_summary() if self.target_manager else {}
                }
            )
            
        except Exception as e:
            self.stage_status[1] = StageStatus.ERROR
            return StageResult(
                success=False,
                status=StageStatus.ERROR,
                message=f"Stage 1 error: {str(e)}"
            )
    
    async def _plan_motion_init(
        self,
        targets: List[Any],
        arm: str,
        action_type: str,
        scene_id: int,
        stage_id: int,
        arm_num: str = "single"  # V2.4: 添加 arm_num 参数
    ) -> Optional[List[Any]]:
        """调用 PlanMotion init (快速规划/IK排序) - 单类型"""
        if not self._plan_motion_callback:
            return None
        
        return await self._plan_motion_callback(
            targets=targets,
            arm=arm,
            action_type=action_type,
            stage="INIT",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num=self._normalize_arm_num(arm_num)  # V2.4: 转换格式
        )
    
    async def _plan_motion_init_zone(
        self,
        zone_data: Any,
        arm: str,
        scene_id: int,
        stage_id: int,
        arm_num: str = "single"  # V2.4: 添加 arm_num 参数
    ) -> Optional[List[Any]]:
        """
        调用 PlanMotion init，发送整个 Zone 的所有点
        
        根据 PlanTarget.msg 文档:
        plan_target[] 是分块的一维数组:
          Block 1: Grasp Target Poses (glist_target: original + symmetric 已融合)
          Block 2: Grasp Offset Poses (glist_offset: original + symmetric 已融合)
          Block 3: Place Target Poses (plist_target)
          Block 4: Place Offset Poses (plist_offset)
        
        Args:
            zone_data: ZoneData 实例
            arm: "LEFT" 或 "RIGHT"
            scene_id: 场景 ID
            stage_id: Stage ID
            
        Returns:
            IK 排序结果列表 (ObjectIKSorted[])
        """
        if not self._plan_motion_callback:
            return None
        
        # 构建完整的 targets 列表，包含 4 个 Block
        all_targets = []
        
        # Block 1: Grasp Target (glist_target)
        for item in zone_data.glist_target:
            all_targets.append({
                'item': item,
                'pose_type': 'target',
                'action_type': 'grasp',
                'pose_variant': getattr(item, 'source', 'original')
            })
        
        # V4.0: Block 2 removed — grasp offset no longer sent.
        # Offset is derived from planCartesianApproach using h_offset_distance.
        # for item in zone_data.glist_offset:
        #     all_targets.append({
        #         'item': item,
        #         'pose_type': 'offset',
        #         'action_type': 'grasp',
        #         'pose_variant': getattr(item, 'source', 'original')
        #     })
        
        # Block 3: Place Target (plist_target)
        for item in zone_data.plist_target:
            all_targets.append({
                'item': item,
                'pose_type': 'target',
                'action_type': 'place',
                'pose_variant': getattr(item, 'source', 'original')  # V3.5: place 也支持 symmetric
            })
        
        # V4.0: Block 4 removed — place offset no longer sent.
        # Offset is derived from planCartesianApproach using h_offset_distance.
        # for item in zone_data.plist_offset:
        #     all_targets.append({
        #         'item': item,
        #         'pose_type': 'offset',
        #         'action_type': 'place',
        #         'pose_variant': getattr(item, 'source', 'original')  # V3.5: place 也支持 symmetric
        #     })
        
        if not all_targets:
            return None
        
        # 调用 PlanMotion init，type=BOTH 表示同时处理 grasp 和 place
        return await self._plan_motion_callback(
            targets=all_targets,
            arm=arm,
            action_type="BOTH",  # 包含 grasp + place
            stage="INIT",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num=self._normalize_arm_num(arm_num)  # V2.4: 转换格式
        )

    # ==================== Stage 1 IK 处理辅助函数 ====================
    
    def _analyze_ik_results(self, ik_results: List[Any]) -> Dict[int, Dict[str, Any]]:
        """
        分析 IK 结果，按 object_id 分组并判断成功状态
        
        一个 object 成功的条件: Grasp 成功 AND Place 成功
        
        Args:
            ik_results: ObjectIKSorted[] 来自 Executor (包含 Grasp + Place 结果)
            
        Returns:
            {obj_id: {'grasp_ok': bool, 'place_ok': bool, 'both_ok': bool, 'cost': float}}
        """
        if not ik_results:
            return {}
        
        obj_status: Dict[int, Dict[str, Any]] = {}
        
        for result in ik_results:
            obj_id = result.object_info.object_id
            action_type = getattr(result.action_comp, 'type', '').upper() if hasattr(result, 'action_comp') else ''
            
            if obj_id not in obj_status:
                obj_status[obj_id] = {
                    'grasp_ok': False, 
                    'place_ok': False, 
                    'both_ok': False,
                    'cost': float('inf')
                }
            
            if action_type == 'GRASP' and result.ik_success:
                obj_status[obj_id]['grasp_ok'] = True
                obj_status[obj_id]['cost'] = min(obj_status[obj_id]['cost'], result.sort_cost)
            elif action_type == 'PLACE' and result.ik_success:
                obj_status[obj_id]['place_ok'] = True
        
        # 计算 both_ok
        for obj_id, status in obj_status.items():
            status['both_ok'] = status['grasp_ok'] and status['place_ok']
        
        return obj_status

    # ==================== Stage 1 IK 处理函数 ====================
    
    async def _process_lr_zone_ik(
        self,
        zone_type: ZoneType,
        arm: str,
        scene_id: int,
        stage_id: int,
        arm_num: str = "single"  # V2.4: 添加 arm_num 参数
    ) -> None:
        """
        处理 LEFT/RIGHT zone 的 IK 求解
        
        规则:
        - 用指定 arm 求解所有物体
        - 成功: 保留在当前 zone，记录 IK 结果
        - 失败: 移动到 SWITCH zone (让另一条臂尝试)
        """
        zone_data = self.wz_manager.get_zone(zone_type)
        
        if not zone_data.glist_target and not zone_data.plist_target:
            return
        
        # 调用 PlanMotion init，发送所有 4 种类型的点
        ik_results = await self._plan_motion_init_zone(
            zone_data=zone_data,
            arm=arm,
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num=arm_num  # V2.4: 传递 arm_num
        )
        
        # [DEBUG] 发布 IK 结果
        self._publish_debug("lr_zone_ik_result", {
            "zone": zone_type.value,
            "arm": arm,
            "ik_results_count": len(ik_results) if ik_results else 0
        })
        
        if not ik_results:
            # 没有返回结果，所有物体移到 SWITCH
            all_obj_ids = set(item.get_object_id() for item in zone_data.glist_target)
            for obj_id in all_obj_ids:
                self.wz_manager.move_object_to_zone(zone_type, ZoneType.SWITCH, obj_id)
            return
        
        # ============================================================
        # 分析 IK 结果，按 object_id 和 action_type 分组
        # 一个 object 成功的条件: Grasp 成功 AND Place 成功
        # ============================================================
        # 结构: {obj_id: {'grasp_ok': bool, 'place_ok': bool}}
        obj_status: Dict[int, Dict[str, bool]] = {}
        
        for result in ik_results:
            obj_id = result.object_info.object_id
            action_type = getattr(result.action_comp, 'type', '').upper() if hasattr(result, 'action_comp') else ''
            
            if obj_id not in obj_status:
                obj_status[obj_id] = {'grasp_ok': False, 'place_ok': False}
            
            if action_type == 'GRASP' and result.ik_success:
                obj_status[obj_id]['grasp_ok'] = True
            elif action_type == 'PLACE' and result.ik_success:
                obj_status[obj_id]['place_ok'] = True
        
        # 判断成功/失败: 必须 Grasp AND Place 都成功
        success_obj_ids = set()
        failed_obj_ids = set()
        
        for obj_id, status in obj_status.items():
            if status['grasp_ok'] and status['place_ok']:
                success_obj_ids.add(obj_id)
            else:
                failed_obj_ids.add(obj_id)
        
        # 移动失败的物体到 SWITCH zone
        for obj_id in failed_obj_ids:
            self.wz_manager.move_object_to_zone(zone_type, ZoneType.SWITCH, obj_id)
            self._publish_debug("lr_zone_ik_failed", {
                "obj_id": obj_id,
                "zone": zone_type.value,
                "moved_to": "SWITCH"
            })
        
        # 对成功的物体按代价排序 (传入所有结果，reorder_by_ik_cost 会正确处理)
        if success_obj_ids:
            reorder_by_ik_cost(self.wz_manager, zone_type, ik_results)
        
        # [DEBUG] 发布处理后的 Zone 状态
        self._publish_debug("lr_zone_after_ik", {
            "zone": zone_type.value,
            "success_count": len(success_obj_ids),
            "failed_count": len(failed_obj_ids),
            "zone_data": self._zone_to_dict(zone_data)
        })
    
    async def _process_dual_arm_zone_ik(
        self,
        zone_type: ZoneType,
        scene_id: int,
        stage_id: int,
        arm_num: str = "ONE"
    ) -> None:
        """
        处理 SHARED/SWITCH zone 的 IK 求解 (左右臂都试)
        
        行为根据 arm_num 不同:
        
        arm_num == "ONE" (Single arm mode):
        - 两边都成功: 选代价小的 arm，移动到对应 zone (LEFT/RIGHT)
        - 只有一边成功: 移动到成功的 zone (LEFT/RIGHT)
        - 两边都失败: 移动到 OOB (OUT_OF_BOUNDARY)
        - 结果: SHARED/SWITCH 变空，物体分布在 L/R/OOB
        
        arm_num == "MULTI" (Dual arm mode):
        - 两边都成功: 记录最优 arm，但保留在当前 zone
        - 只有一边成功: 记录成功的 arm，保留在当前 zone
        - 两边都失败: 移动到 OOB
        - 结果: 成功物体保留在 SHARED/SWITCH，Stage 2 两阶段处理
        """
        zone_data = self.wz_manager.get_zone(zone_type)
        
        if not zone_data.glist_target and not zone_data.plist_target:
            return
        
        # 用 LEFT arm 求解
        left_results = await self._plan_motion_init_zone(
            zone_data=zone_data,
            arm="LEFT",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num=arm_num  # V2.4: 传递 arm_num
        )
        
        # 用 RIGHT arm 求解
        right_results = await self._plan_motion_init_zone(
            zone_data=zone_data,
            arm="RIGHT",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num=arm_num  # V2.4: 传递 arm_num
        )
        
        # [DEBUG] 发布 IK 结果
        self._publish_debug("dual_arm_zone_ik_result", {
            "zone": zone_type.value,
            "left_results_count": len(left_results) if left_results else 0,
            "right_results_count": len(right_results) if right_results else 0
        })
        
        # 收集所有物体 ID
        all_obj_ids = set(item.get_object_id() for item in zone_data.glist_target)
        
        # ============================================================
        # 使用 _analyze_ik_results 分析 LEFT/RIGHT 结果
        # 成功条件: Grasp 成功 AND Place 成功 (不是简单的 ik_success)
        # ============================================================
        left_analysis = self._analyze_ik_results(left_results) if left_results else {}
        right_analysis = self._analyze_ik_results(right_results) if right_results else {}
        
        # 构建代价表: obj_id -> {left_ok, left_cost, right_ok, right_cost}
        cost_map = {}
        for obj_id in all_obj_ids:
            # LEFT: 必须 grasp_ok AND place_ok
            left_info = left_analysis.get(obj_id, {})
            left_ok = left_info.get('grasp_ok', False) and left_info.get('place_ok', False)
            left_cost = left_info.get('cost', float('inf'))
            
            # RIGHT: 必须 grasp_ok AND place_ok
            right_info = right_analysis.get(obj_id, {})
            right_ok = right_info.get('grasp_ok', False) and right_info.get('place_ok', False)
            right_cost = right_info.get('cost', float('inf'))
            
            cost_map[obj_id] = {
                'left_ok': left_ok, 'left_cost': left_cost,
                'right_ok': right_ok, 'right_cost': right_cost
            }
            
            # [DEBUG] 发布分析结果
            self._publish_debug("dual_arm_analysis", {
                "obj_id": obj_id,
                "left": {"grasp_ok": left_info.get('grasp_ok'), "place_ok": left_info.get('place_ok'), "final_ok": left_ok},
                "right": {"grasp_ok": right_info.get('grasp_ok'), "place_ok": right_info.get('place_ok'), "final_ok": right_ok}
            })
        
        # 决策并移动 (根据 arm_num 决定行为)
        for obj_id, info in cost_map.items():
            target_zone = None
            assigned_arm = None  # 记录选定的手臂
            
            if info['left_ok'] and info['right_ok']:
                # 两边都成功，选代价小的
                if info['left_cost'] <= info['right_cost']:
                    assigned_arm = "LEFT"
                    target_zone = ZoneType.LEFT
                else:
                    assigned_arm = "RIGHT"
                    target_zone = ZoneType.RIGHT
                self._publish_debug("dual_arm_ik_decision", {
                    "obj_id": obj_id, "result": "both_ok",
                    "left_cost": info['left_cost'], "right_cost": info['right_cost'],
                    "selected_arm": assigned_arm
                })
            elif info['left_ok']:
                assigned_arm = "LEFT"
                target_zone = ZoneType.LEFT
                self._publish_debug("dual_arm_ik_decision", {
                    "obj_id": obj_id, "result": "left_only", "selected_arm": "LEFT"
                })
            elif info['right_ok']:
                assigned_arm = "RIGHT"
                target_zone = ZoneType.RIGHT
                self._publish_debug("dual_arm_ik_decision", {
                    "obj_id": obj_id, "result": "right_only", "selected_arm": "RIGHT"
                })
            else:
                # 两边都失败，移到 OOB (无论哪种模式)
                target_zone = ZoneType.OUT_OF_BOUNDARY
                self._publish_debug("dual_arm_ik_decision", {
                    "obj_id": obj_id, "result": "both_failed", "target": "OOB"
                })
            
            # 根据 arm_num 决定是否移动
            if arm_num == "ONE":
                # Single arm mode: 成功的移动到 L/R zone
                if target_zone != zone_type:
                    self.wz_manager.move_object_to_zone(zone_type, target_zone, obj_id)
                    self._publish_debug("zone_move", {
                        "mode": "ONE", "obj_id": obj_id,
                        "from": zone_type.value, "to": target_zone.value
                    })
            else:
                # MULTI (Dual arm) mode: 成功的保留在当前 zone，只移动失败的
                if target_zone == ZoneType.OUT_OF_BOUNDARY:
                    self.wz_manager.move_object_to_zone(zone_type, target_zone, obj_id)
                    self._publish_debug("zone_move", {
                        "mode": "MULTI", "obj_id": obj_id,
                        "from": zone_type.value, "to": "OOB", "reason": "both_failed"
                    })
                else:
                    # 保留在当前 zone，但记录选定的手臂到物体上
                    self._set_assigned_arm(zone_data, obj_id, assigned_arm)
                    self._publish_debug("assigned_arm_set", {
                        "mode": "MULTI", "obj_id": obj_id,
                        "zone": zone_type.value, "assigned_arm": assigned_arm
                    })
        
        # [DEBUG] 发布处理后的状态
        self._publish_debug("dual_arm_zone_after_ik", {
            "zone": zone_type.value,
            "zone_data": self._zone_to_dict(zone_data)
        })
    
    def _set_assigned_arm(self, zone_data: Any, obj_id: int, arm: str) -> None:
        """为 SHARED/SWITCH zone 中的物体设置 assigned_arm
        
        注意: 同一 obj_id 可能有多个 item (original + symmetric)，
        需要遍历所有匹配项而不是 break
        """
        for item in zone_data.glist_target:
            if item.get_object_id() == obj_id:
                item.assigned_arm = arm
                # 不 break，继续遍历 (可能有 symmetric)
        for item in zone_data.glist_offset:
            if item.get_object_id() == obj_id:
                item.assigned_arm = arm
        for item in zone_data.plist_target:
            if item.get_object_id() == obj_id:
                item.assigned_arm = arm
        for item in zone_data.plist_offset:
            if item.get_object_id() == obj_id:
                item.assigned_arm = arm

    # ==================== Stage 2: 双臂执行作业 ====================
    
    async def stage_armsAllocation(
        self,
        arm_num: str,
        scene_id: int,
        stage_id: int = 2
    ) -> StageResult:
        """
        Stage 2: 双臂执行作业
        
        根据文档 C.2:
        - arm_num == "ONE" -> armSingle()
        - arm_num == "MULTI" -> armDual()
        
        Args:
            arm_num: "ONE" 或 "MULTI"
            scene_id: 场景 ID
            stage_id: Stage ID (默认 2)
            
        Returns:
            StageResult
        """
        self.current_stage = 2
        self.stage_status[2] = StageStatus.IN_PROGRESS
        
        try:
            if arm_num == "ONE":
                result = await self._arm_single(scene_id, stage_id)
            elif arm_num == "MULTI":
                result = await self._arm_dual(scene_id, stage_id)
            else:
                return StageResult(
                    success=False,
                    status=StageStatus.ERROR,
                    message=f"Invalid arm_num: {arm_num}"
                )
            
            self.stage_status[2] = result.status
            return result
            
        except Exception as e:
            self.stage_status[2] = StageStatus.ERROR
            return StageResult(
                success=False,
                status=StageStatus.ERROR,
                message=f"Stage 2 error: {str(e)}"
            )
    
    async def _arm_single(self, scene_id: int, stage_id: int) -> StageResult:
        """
        单臂执行模式
        
        执行流程 (Stage 1 完成后):
        - LEFT zone: 用 LEFT arm 执行
        - RIGHT zone: 用 RIGHT arm 执行
        
        注意: Stage 1 已将 SHARED/SWITCH zone 的物体分配到 LEFT/RIGHT，
        所以这些 zone 应该是空的。如果不为空，会打印警告。
        """
        # [闭环检查] SHARED/SWITCH zone 必须为空 (ONE 模式下 Stage 1 应该已清空)
        shared_zone = self.wz_manager.shared()
        switch_zone = self.wz_manager.switch()
        
        # 如果有残留物体，强制移入 doubleCheck (异常兜底)
        for zone_type, zone_data in [(ZoneType.SHARED, shared_zone), (ZoneType.SWITCH, switch_zone)]:
            if zone_data.glist_target:
                self._publish_debug("arm_single_zone_not_empty", {
                    "zone": zone_type.value,
                    "count": len(zone_data.glist_target),
                    "action": "force_move_to_doubleCheck"
                })
                # 强制移入 doubleCheck
                for item in list(zone_data.glist_target):
                    self.wz_manager.move_to_double_check(zone_type, item.get_object_id())
        
        # [重新计算] 清理后再统计 total_objects，确保准确
        completed_objects = 0
        total_objects = self._count_total_objects()
        
        # [DEBUG] 发布 Stage 2 Single 开始 (详细数据)
        self._publish_debug("stage2_arm_single_start", {
            "mode": "SINGLE",
            "total_objects": total_objects,
            "zone_summary": self.wz_manager.get_zone_summary(),
            "execution_plan": {
                "left_zone": {
                    "count": len(self.wz_manager.left().glist_target),
                    "objects": [item.get_object_id() for item in self.wz_manager.left().glist_target]
                },
                "right_zone": {
                    "count": len(self.wz_manager.right().glist_target),
                    "objects": [item.get_object_id() for item in self.wz_manager.right().glist_target]
                },
                "shared_remaining": len(shared_zone.glist_target),
                "switch_remaining": len(switch_zone.glist_target)
            }
        })
        
        # 执行 left 和 right 区域
        for zone_type, arm in [(ZoneType.LEFT, "LEFT"), (ZoneType.RIGHT, "RIGHT")]:
            zone_data = self.wz_manager.get_zone(zone_type)
            
            while zone_data.glist_target:
                if self._cancel_requested:
                    return StageResult(
                        success=False,
                        status=StageStatus.CANCELLED,
                        message=f"Cancelled after {completed_objects} objects"
                    )
                
                # 取出第一个 (已按 IK cost 排序)
                grasp_item = zone_data.glist_target[0]
                object_id = grasp_item.get_object_id()
                
                # [DEBUG] 发布当前执行的物体
                self._publish_debug("execute_object_start", {
                    "zone": zone_type.value,
                    "arm": arm,
                    "object_id": object_id,
                    "completed": completed_objects,
                    "total": total_objects
                })
                
                # 执行抓放
                success = await self._execute_grasp_place(
                    grasp_item=grasp_item,
                    arm=arm,
                    scene_id=scene_id,
                    stage_id=stage_id
                )
                
                # [DEBUG] 发布执行结果
                self._publish_debug("execute_object_result", {
                    "zone": zone_type.value,
                    "arm": arm,
                    "object_id": object_id,
                    "success": success
                })
                
                if success:
                    # 移除该 object_id 的所有 item (包括 original + symmetric)
                    # 注意: 同一 object_id 可能有多个 item 在 glist_target 中
                    zone_data.glist_target = [
                        item for item in zone_data.glist_target 
                        if item.get_object_id() != object_id
                    ]
                    # 同时清理相关的 offset 和 place 数据
                    zone_data.glist_offset = [
                        item for item in zone_data.glist_offset 
                        if item.get_object_id() != object_id
                    ]
                    zone_data.plist_target = [
                        item for item in zone_data.plist_target 
                        if item.get_object_id() != object_id
                    ]
                    zone_data.plist_offset = [
                        item for item in zone_data.plist_offset 
                        if item.get_object_id() != object_id
                    ]
                    completed_objects += 1
                    
                    # 发送进度反馈
                    if self._feedback_callback:
                        await self._feedback_callback(
                            stage_id=stage_id,
                            message=f"Completed object {object_id}",
                            completed=completed_objects,
                            total=total_objects
                        )
                else:
                    # 移动到 double_check
                    self.wz_manager.move_to_double_check(zone_type, object_id)
        
        # 注意: SHARED/SWITCH zone 不在这里处理
        # 它们在 Stage 1 的 _process_dual_arm_zone_ik() 中已被清空
        # 物体已分配到 LEFT/RIGHT zone 或移动到 OOB
        
        # 清空缓存
        self.wz_manager.clear_all_caches()
        
        # [DEBUG] 发布 Stage 2 Single 完成 (详细数据)
        self._publish_debug("stage2_arm_single_complete", {
            "mode": "SINGLE",
            "completed": completed_objects,
            "total": total_objects,
            "success_rate": f"{(completed_objects/total_objects*100):.1f}%" if total_objects > 0 else "N/A",
            "final_zone_summary": self.wz_manager.get_zone_summary(),
            "double_check": {
                "count": len(self.wz_manager.double_check().glist_target),
                "objects": [item.get_object_id() for item in self.wz_manager.double_check().glist_target]
            }
        })
        
        return StageResult(
            success=True,
            status=StageStatus.COMPLETED,
            message=f"Stage 2 (single) completed: {completed_objects}/{total_objects}",
            data={"completed": completed_objects, "total": total_objects}
        )
    
    async def _arm_dual(self, scene_id: int, stage_id: int) -> StageResult:
        """
        双臂同步执行模式 (MULTI arm mode)
        
        Stage 1 完成后 (arm_num="MULTI") 的区域状态:
        - LEFT zone: 分配给左臂的物体 (IK 已通过)
        - RIGHT zone: 分配给右臂的物体 (IK 已通过)
        - SHARED zone: 两臂都可达的物体，保留在此 (IK 已通过，已选定最优 arm)
        - SWITCH zone: 跨区域物体，保留在此 (IK 已通过，已选定最优 arm)
        - OOB zone: IK 求解失败的物体
        
        执行流程 (两阶段):
        阶段 1: LEFT & RIGHT zone - 双臂 14DOF 融合规划执行
            - 同时取 left/right 各一个物体
            - 融合为 14DOF 规划 (grasp_free + offset/place + place_offset)
            - 执行融合轨迹
        
        阶段 2: SHARED → SWITCH zone - 单臂 7DOF 串行执行
            - 先处理 SHARED zone，再处理 SWITCH zone
            - 使用 Stage 1 选定的最优 arm
            - 串行 7DOF 规划执行
        """
        completed_objects = 0
        total_objects = self._count_total_objects()
        
        # 获取各 zone 数据
        left_zone = self.wz_manager.left()
        right_zone = self.wz_manager.right()
        shared_zone = self.wz_manager.shared()
        switch_zone = self.wz_manager.switch()
        
        # [DEBUG] 发布 Stage 2 Dual 开始 (详细数据)
        self._publish_debug("stage2_arm_dual_start", {
            "mode": "DUAL",
            "total_objects": total_objects,
            "zone_summary": self.wz_manager.get_zone_summary(),
            "execution_plan": {
                "phase1": {
                    "description": "14DOF fusion planning for LEFT & RIGHT zones",
                    "zones": ["left", "right"],
                    "left_zone": {
                        "count": len(left_zone.glist_target),
                        "objects": [item.get_object_id() for item in left_zone.glist_target]
                    },
                    "right_zone": {
                        "count": len(right_zone.glist_target),
                        "objects": [item.get_object_id() for item in right_zone.glist_target]
                    }
                },
                "phase2": {
                    "description": "7DOF serial execution for SHARED & SWITCH zones",
                    "zones": ["shared", "switch"],
                    "shared_zone": {
                        "count": len(shared_zone.glist_target),
                        "objects": [item.get_object_id() for item in shared_zone.glist_target]
                    },
                    "switch_zone": {
                        "count": len(switch_zone.glist_target),
                        "objects": [item.get_object_id() for item in switch_zone.glist_target]
                    }
                }
            }
        })
        
        # ==================== 阶段 1: LEFT & RIGHT zone 14DOF 融合 ====================
        self._publish_debug("phase1_start", {"description": "L&R zone 14DOF fusion"})
        
        while left_zone.glist_target or right_zone.glist_target:
            if self._cancel_requested:
                return StageResult(
                    success=False,
                    status=StageStatus.CANCELLED,
                    message=f"Cancelled in Phase 1 after {completed_objects} objects"
                )
            
            # 准备双臂执行 (各取一个物体)
            left_item = left_zone.glist_target[0] if left_zone.glist_target else None
            right_item = right_zone.glist_target[0] if right_zone.glist_target else None
            
            left_object_id = left_item.get_object_id() if left_item else None
            right_object_id = right_item.get_object_id() if right_item else None
            
            # [DEBUG] 发布双臂执行开始
            self._publish_debug("phase1_execute_dual", {
                "left_object_id": left_object_id,
                "right_object_id": right_object_id,
                "completed": completed_objects,
                "total": total_objects
            })
            
            # 执行双臂抓放 (14DOF 融合)
            success_left, success_right = await self._execute_dual_grasp_place(
                left_item=left_item,
                right_item=right_item,
                scene_id=scene_id,
                stage_id=stage_id
            )
            
            # 处理左臂结果
            if left_item:
                if success_left:
                    # 移除该 object_id 的所有 item (包括 original + symmetric)
                    left_obj_id = left_item.get_object_id()
                    left_zone.glist_target = [
                        item for item in left_zone.glist_target
                        if item.get_object_id() != left_obj_id
                    ]
                    left_zone.glist_offset = [
                        item for item in left_zone.glist_offset
                        if item.get_object_id() != left_obj_id
                    ]
                    left_zone.plist_target = [
                        item for item in left_zone.plist_target
                        if item.get_object_id() != left_obj_id
                    ]
                    left_zone.plist_offset = [
                        item for item in left_zone.plist_offset
                        if item.get_object_id() != left_obj_id
                    ]
                    completed_objects += 1
                else:
                    self.wz_manager.move_to_double_check(
                        ZoneType.LEFT, left_item.get_object_id()
                    )
            
            # 处理右臂结果
            if right_item:
                if success_right:
                    # 移除该 object_id 的所有 item (包括 original + symmetric)
                    right_obj_id = right_item.get_object_id()
                    right_zone.glist_target = [
                        item for item in right_zone.glist_target
                        if item.get_object_id() != right_obj_id
                    ]
                    right_zone.glist_offset = [
                        item for item in right_zone.glist_offset
                        if item.get_object_id() != right_obj_id
                    ]
                    right_zone.plist_target = [
                        item for item in right_zone.plist_target
                        if item.get_object_id() != right_obj_id
                    ]
                    right_zone.plist_offset = [
                        item for item in right_zone.plist_offset
                        if item.get_object_id() != right_obj_id
                    ]
                    completed_objects += 1
                else:
                    self.wz_manager.move_to_double_check(
                        ZoneType.RIGHT, right_item.get_object_id()
                    )
            
            # 发送进度反馈
            if self._feedback_callback:
                await self._feedback_callback(
                    stage_id=stage_id,
                    message=f"Phase 1 progress",
                    completed=completed_objects,
                    total=total_objects
                )
        
        phase1_completed = completed_objects
        self._publish_debug("phase1_complete", {"phase1_completed": phase1_completed})
        
        # ==================== 阶段 2: SHARED → SWITCH zone 7DOF 串行 ====================
        self._publish_debug("phase2_start", {"description": "SHARED/SWITCH zone 7DOF serial"})
        
        # 先处理 SHARED zone，再处理 SWITCH zone
        for zone_type, zone_data in [(ZoneType.SHARED, shared_zone), (ZoneType.SWITCH, switch_zone)]:
            zone_name = zone_type.value
            
            while zone_data.glist_target:
                if self._cancel_requested:
                    return StageResult(
                        success=False,
                        status=StageStatus.CANCELLED,
                        message=f"Cancelled in Phase 2 ({zone_name}) after {completed_objects} objects"
                    )
                
                # 取出第一个物体
                grasp_item = zone_data.glist_target[0]
                object_id = grasp_item.get_object_id()
                
                # 获取 Stage 1 选定的手臂 (必须有值，否则属于逻辑异常)
                assigned_arm = getattr(grasp_item, 'assigned_arm', None)
                
                # [闭环检查] assigned_arm 必须存在
                if not assigned_arm:
                    self._publish_debug("phase2_missing_assigned_arm", {
                        "zone": zone_name,
                        "object_id": object_id,
                        "action": "move_to_doubleCheck"
                    })
                    # 移入 doubleCheck 并跳过
                    self.wz_manager.move_to_double_check(zone_type, object_id)
                    continue
                
                # [DEBUG] 发布单臂执行开始
                self._publish_debug("phase2_execute_single", {
                    "zone": zone_name,
                    "arm": assigned_arm,
                    "object_id": object_id,
                    "completed": completed_objects,
                    "total": total_objects
                })
                
                # 执行单臂抓放 (7DOF)
                success = await self._execute_grasp_place(
                    grasp_item=grasp_item,
                    arm=assigned_arm,
                    scene_id=scene_id,
                    stage_id=stage_id
                )
                
                if success:
                    # 移除该 object_id 的所有 item (包括 original + symmetric)
                    zone_data.glist_target = [
                        item for item in zone_data.glist_target
                        if item.get_object_id() != object_id
                    ]
                    zone_data.glist_offset = [
                        item for item in zone_data.glist_offset
                        if item.get_object_id() != object_id
                    ]
                    zone_data.plist_target = [
                        item for item in zone_data.plist_target
                        if item.get_object_id() != object_id
                    ]
                    zone_data.plist_offset = [
                        item for item in zone_data.plist_offset
                        if item.get_object_id() != object_id
                    ]
                    completed_objects += 1
                else:
                    # 移动到 double_check
                    self.wz_manager.move_to_double_check(zone_type, object_id)
                
                # 发送进度反馈
                if self._feedback_callback:
                    await self._feedback_callback(
                        stage_id=stage_id,
                        message=f"Phase 2 ({zone_name}) progress",
                        completed=completed_objects,
                        total=total_objects
                    )
        
        phase2_completed = completed_objects - phase1_completed
        
        # [DEBUG] 发布 Stage 2 Dual 完成 (详细数据)
        self._publish_debug("stage2_arm_dual_complete", {
            "mode": "DUAL",
            "completed": completed_objects,
            "total": total_objects,
            "success_rate": f"{(completed_objects/total_objects*100):.1f}%" if total_objects > 0 else "N/A",
            "phase1_completed": phase1_completed,
            "phase2_completed": phase2_completed,
            "phase1_rate": f"{(phase1_completed/total_objects*100):.1f}%" if total_objects > 0 else "N/A",
            "phase2_rate": f"{(phase2_completed/total_objects*100):.1f}%" if total_objects > 0 else "N/A",
            "final_zone_summary": self.wz_manager.get_zone_summary(),
            "double_check": {
                "count": len(self.wz_manager.double_check().glist_target),
                "objects": [item.get_object_id() for item in self.wz_manager.double_check().glist_target]
            }
        })
        
        return StageResult(
            success=True,
            status=StageStatus.COMPLETED,
            message=f"Stage 2 (dual) completed: {completed_objects}/{total_objects} "
                    f"(P1={phase1_completed}, P2={phase2_completed})",
            data={
                "completed": completed_objects,
                "total": total_objects,
                "phase1_completed": phase1_completed,
                "phase2_completed": phase2_completed
            }
        )
    
    async def _execute_grasp_place(
        self,
        grasp_item: Any,
        arm: str,
        scene_id: int,
        stage_id: int
    ) -> bool:
        """
        执行单个物体的抓放 (7DOF 单臂模式)
        
        关键修正 (2026-02-03):
        - 统一目标格式：同时发送 grasp_item + place_item
        - 与 _execute_dual_grasp_place 保持一致的接口风格
        - Executor 会从规划结果中提取轨迹并执行
        """
        if not self._plan_motion_callback or not self._execute_motion_callback:
            return False
        
        object_id = grasp_item.get_object_id()
        
        # 1. 查找对应的 place 点
        place_item = self._find_place_for_object(object_id)
        if not place_item:
            self._publish_debug("execute_grasp_place_error", {
                "object_id": object_id,
                "arm": arm,
                "error": "place_item not found"
            })
            return False
        
        # 2. 构建统一的目标格式 (与双臂模式一致)
        single_target = [{
            'grasp_item': grasp_item,
            'place_item': place_item,
            'arm': arm,
            'object_id': object_id
        }]
        
        # [DEBUG] 发布规划请求
        self._publish_debug("single_arm_planning_request", {
            "object_id": object_id,
            "arm": arm,
            "planning_mode": "7DOF_SINGLE"
        })
        
        # 3. 调用 PlanMotion evaluate - 7DOF 单臂规划
        plan_result = await self._plan_motion_callback(
            targets=single_target,
            arm=arm,  # LEFT 或 RIGHT
            action_type="BOTH",  # grasp + place
            stage="EVALUATE",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num="single"  # V2.4: 单臂模式使用 single
        )
        
        if not plan_result:
            self._publish_debug("single_arm_planning_failed", {
                "object_id": object_id,
                "arm": arm,
                "reason": "PlanMotion returned None"
            })
            return False
        
        # 4. 解析规划结果
        # 选取有效的 planINFO（traj_id > 0 且 object_id 匹配）
        planINFO = None
        if isinstance(plan_result, dict):
            planINFO = plan_result.get(arm.lower()) or plan_result.get('plan_info')
        elif isinstance(plan_result, list):
            for item in plan_result:
                try:
                    if getattr(item, 'traj_id', 0) > 0 and \
                       getattr(getattr(item, 'object_info', None), 'object_id', 0) == object_id:
                        planINFO = item
                        break
                except Exception:
                    continue
        else:
            planINFO = plan_result
        
        if not planINFO:
            self._publish_debug("single_arm_planning_failed", {
                "object_id": object_id,
                "arm": arm,
                "reason": "No valid planINFO in result"
            })
            return False
        
        # 4.5 检查 planning 是否真正成功 (traj_id > 0)
        # planINFO 可能是 PlanOneInfo 对象或 dict
        traj_id = 0
        if hasattr(planINFO, 'traj_id'):
            traj_id = planINFO.traj_id
        elif isinstance(planINFO, dict):
            traj_id = planINFO.get('traj_id', 0)
        
        if traj_id <= 0:
            self._publish_debug("single_arm_planning_failed", {
                "object_id": object_id,
                "arm": arm,
                "reason": f"Planning failed: traj_id={traj_id}"
            })
            return False
        
        # [DEBUG] 发布规划成功
        self._publish_debug("single_arm_planning_success", {
            "object_id": object_id,
            "arm": arm,
            "traj_id": traj_id
        })
        
        # 5. ExecutionMotion - 单臂执行
        result = await self._execute_motion_callback(
            arm=arm,
            plan_info_left=planINFO if arm == "LEFT" else None,
            plan_info_right=planINFO if arm == "RIGHT" else None
        )
        
        # 解析执行结果
        success = False
        if isinstance(result, dict):
            if 'success' in result:
                success = result.get('success', False)
            elif f'success_{arm.lower()}' in result:
                success = result.get(f'success_{arm.lower()}', False)
            elif arm.lower() in result:
                success = result.get(arm.lower(), {}).get('success', False)
        
        return success
    
    async def _execute_dual_grasp_place(
        self,
        left_item: Optional[Any],
        right_item: Optional[Any],
        scene_id: int,
        stage_id: int
    ) -> Tuple[bool, bool]:
        """
        执行双臂同步抓放
        
        关键理解 (2026-01-30 修正):
        - ExecutionMotion 的 type_A = 左臂物体 planINFO
        - ExecutionMotion 的 type_B = 右臂物体 planINFO
        - Executor 会分别从 traj_Holder 提取两个物体的 grasp+place 轨迹
        - 然后调用 DualArmAction 同时执行
        """
        if not self._plan_motion_callback or not self._execute_motion_callback:
            return False, False
        
        left_planINFO = None
        right_planINFO = None
        
        # ============================================================
        # 关键修正 (2026-02-03):
        # Phase 1 双臂规划必须**同时发送**左右物体给 MoveIt 做 14DOF 融合规划
        # 这是为了碰撞检测和避障需求
        # ExecutionMotion 只负责重新分配 free_space 和 linear pilz 轨迹段
        # ============================================================
        
        # 1. 收集双臂目标
        dual_targets = []
        left_object_id = None
        right_object_id = None
        
        if left_item:
            left_object_id = left_item.get_object_id()
            left_place_item = self._find_place_for_object(left_object_id)
            if left_place_item:
                dual_targets.append({
                    'grasp_item': left_item,
                    'place_item': left_place_item,
                    'arm': 'LEFT',
                    'object_id': left_object_id
                })
        
        if right_item:
            right_object_id = right_item.get_object_id()
            right_place_item = self._find_place_for_object(right_object_id)
            if right_place_item:
                dual_targets.append({
                    'grasp_item': right_item,
                    'place_item': right_place_item,
                    'arm': 'RIGHT',
                    'object_id': right_object_id
                })
        
        if not dual_targets:
            return False, False
        
        # [DEBUG] 发布双臂融合规划请求
        self._publish_debug("phase1_dual_planning_request", {
            "left_object_id": left_object_id,
            "right_object_id": right_object_id,
            "planning_mode": "14DOF_FUSION",
            "target_count": len(dual_targets)
        })
        
        # 2. 调用 PlanMotion evaluate - 14DOF 融合规划
        # 同时发送左右臂的 grasp + place 目标
        dual_plan = await self._plan_motion_callback(
            targets=dual_targets,  # 包含左右两个物体的完整信息
            arm="DUAL",  # 关键: 指定为 DUAL 模式
            action_type="BOTH",  # grasp + place
            stage="EVALUATE",
            scene_id=scene_id,
            stage_id=stage_id,
            arm_num="multi"  # V2.4: 双臂模式使用 multi
        )
        
        if not dual_plan:
            # 14DOF 规划失败，尝试回退到单臂规划
            self._publish_debug("phase1_dual_planning_failed", {
                "left_object_id": left_object_id,
                "right_object_id": right_object_id,
                "reason": "MoveIt 14DOF planning failed",
                "fallback": "attempting single-arm planning"
            })
            
            # 回退: 分别尝试单臂规划
            success_left = False
            success_right = False
            
            if left_item:
                success_left = await self._execute_grasp_place(
                    grasp_item=left_item,
                    arm="LEFT",
                    scene_id=scene_id,
                    stage_id=stage_id
                )
            
            if right_item:
                success_right = await self._execute_grasp_place(
                    grasp_item=right_item,
                    arm="RIGHT",
                    scene_id=scene_id,
                    stage_id=stage_id
                )
            
            return success_left, success_right
        
        # 3. 解析双臂规划结果
        # dual_plan 应包含左右臂的 planINFO (14DOF 轨迹信息)
        left_planINFO = None
        right_planINFO = None
        
        if isinstance(dual_plan, dict):
            left_planINFO = dual_plan.get('left')
            right_planINFO = dual_plan.get('right')
        elif isinstance(dual_plan, list) and len(dual_plan) == 2:
            left_planINFO = dual_plan[0] if left_item else None
            right_planINFO = dual_plan[1] if right_item else None
        
        # [DEBUG] 发布规划结果
        self._publish_debug("phase1_dual_planning_success", {
            "left_object_id": left_object_id,
            "right_object_id": right_object_id,
            "left_plan_received": left_planINFO is not None,
            "right_plan_received": right_planINFO is not None
        })
        
        # 3. ExecutionMotion - 双臂执行
        # type_A = 左臂物体 planINFO, type_B = 右臂物体 planINFO
        if left_planINFO or right_planINFO:
            result = await self._execute_motion_callback(
                arm="DUAL",
                plan_info_left=left_planINFO,
                plan_info_right=right_planINFO
            )
            
            # [兼容多种返回格式]
            # 格式1: {'success_left': bool, 'success_right': bool}
            # 格式2: {'success': bool} (两臂同时成功/失败)
            # 格式3: {'left': {'success': bool}, 'right': {'success': bool}}
            if isinstance(result, dict):
                if 'success_left' in result:
                    success_left = result.get('success_left', False) if left_planINFO else False
                    success_right = result.get('success_right', False) if right_planINFO else False
                elif 'success' in result:
                    # 统一结果，两臂同时判定
                    unified = result.get('success', False)
                    success_left = unified if left_planINFO else False
                    success_right = unified if right_planINFO else False
                elif 'left' in result or 'right' in result:
                    success_left = result.get('left', {}).get('success', False) if left_planINFO else False
                    success_right = result.get('right', {}).get('success', False) if right_planINFO else False
                else:
                    success_left = False
                    success_right = False
            else:
                success_left = False
                success_right = False
            
            return success_left, success_right
        
        return False, False
    
    def _find_place_for_object(self, object_id: int) -> Optional[Any]:
        """根据 object_id 查找放置点 (搜索所有 zone，包括 DOUBLE_CHECK)"""
        for zone_type in [ZoneType.LEFT, ZoneType.RIGHT, ZoneType.SHARED, ZoneType.SWITCH, ZoneType.DOUBLE_CHECK]:
            zone_data = self.wz_manager.get_zone(zone_type)
            for item in zone_data.plist_target:
                if item.get_object_id() == object_id:
                    return item
        return None
    
    def _count_total_objects(self) -> int:
        """统计总物体数量 (所有可执行 zone)"""
        total = 0
        for zone_type in [ZoneType.LEFT, ZoneType.RIGHT, ZoneType.SHARED, ZoneType.SWITCH]:
            zone_data = self.wz_manager.get_zone(zone_type)
            total += len(zone_data.glist_target)
        return total
    
    # ==================== Stage 3: 双臂回到指定位置 ====================
    
    async def stage_armReset(self, stage_id: int = 3) -> StageResult:
        """
        Stage 3: 双臂回到 GP State
        
        根据文档 C.3:
        1. 检查手臂状态，确认都处于 Ready
        2. 等待上一条 ExecutionMotion 结束
        3. 调用 Back2GP_State Service
        
        Returns:
            StageResult
        """
        self.current_stage = 3
        self.stage_status[3] = StageStatus.IN_PROGRESS
        
        # [DEBUG] 发布 Stage 3 开始 (详细数据)
        self._publish_debug("stage3_arm_reset_start", {
            "stage": "RESET",
            "final_zone_summary": self.wz_manager.get_zone_summary() if self.wz_manager else {},
            "double_check": {
                "count": len(self.wz_manager.double_check().glist_target) if self.wz_manager else 0,
                "objects": [item.get_object_id() for item in self.wz_manager.double_check().glist_target] if self.wz_manager else []
            },
            "task_summary": {
                "stage1_status": self.stage_status[1].value,
                "stage2_status": self.stage_status[2].value
            }
        })
        
        try:
            # [取消检查点]
            if self._cancel_requested:
                self.stage_status[3] = StageStatus.CANCELLED
                return StageResult(
                    success=False,
                    status=StageStatus.CANCELLED,
                    message="Stage 3 cancelled before execution"
                )
            
            # 1. 检查手臂状态
            if self._check_arm_states_callback:
                arm_ready = await self._check_arm_states_callback()
                if not arm_ready:
                    # [DEBUG] 发布手臂检查失败
                    self._publish_debug("stage3_arm_check_failed", {"arm_ready": False})
                    return StageResult(
                        success=False,
                        status=StageStatus.ERROR,
                        message="Arms not ready for reset"
                    )
            
            # 2. 调用 Back2GP_State Service
            if self._back_to_gp_callback:
                result = await self._back_to_gp_callback()
                
                if result.get('success', False):
                    self.stage_status[3] = StageStatus.COMPLETED
                    # [DEBUG] 发布 Stage 3 完成 (详细数据)
                    self._publish_debug("stage3_arm_reset_complete", {
                        "success": True,
                        "message": "Arms reset to GP state",
                        "final_task_summary": {
                            "stage1": self.stage_status[1].value,
                            "stage2": self.stage_status[2].value,
                            "stage3": self.stage_status[3].value,
                            "unprocessed_objects": len(self.wz_manager.double_check().glist_target) if self.wz_manager else 0
                        }
                    })
                    return StageResult(
                        success=True,
                        status=StageStatus.COMPLETED,
                        message="Stage 3 completed: Arms reset to GP state"
                    )
                else:
                    # [DEBUG] 发布 Stage 3 失败
                    self._publish_debug("stage3_arm_reset_failed", {
                        "success": False,
                        "message": result.get('message', 'Unknown error')
                    })
                    return StageResult(
                        success=False,
                        status=StageStatus.ERROR,
                        message=f"Reset failed: {result.get('message', 'Unknown error')}"
                    )
            else:
                # 没有回调，直接标记完成
                self.stage_status[3] = StageStatus.COMPLETED
                # [DEBUG] 发布 Stage 3 完成 (无回调)
                self._publish_debug("stage3_arm_reset_complete", {
                    "success": True,
                    "message": "Completed (no reset callback)"
                })
                return StageResult(
                    success=True,
                    status=StageStatus.COMPLETED,
                    message="Stage 3 completed (no reset callback)"
                )
                
        except Exception as e:
            self.stage_status[3] = StageStatus.ERROR
            # [DEBUG] 发布 Stage 3 异常
            self._publish_debug("stage3_arm_reset_error", {
                "error": str(e)
            })
            return StageResult(
                success=False,
                status=StageStatus.ERROR,
                message=f"Stage 3 error: {str(e)}"
            )
