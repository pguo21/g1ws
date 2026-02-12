"""
g1_strategy.utils.task_functions
================================

Task 层核心函数

根据架构设计文档定义 (高层-任务决策层g1_strategy_task.md V1.6 B.4, B.5):
- handlePTS(): Pose 处理函数
- assignedPTS(): Pose 分配函数

Debug 控制:
- 设置 DEBUG_VERBOSE = True 开启详细日志
- Debug 数据发布到 task_debug/bulk_data topic (由 TaskStageManager 处理)
"""

from typing import Dict, List, Any, Optional, Tuple
from geometry_msgs.msg import PoseStamped
import os

from .target_lists import (
    TargetListManager, 
    GraspTargetItem, 
    PlaceTargetItem,
    HOffset
)
from .work_zone import (
    WorkZoneManager, 
    ZoneType, 
    ZoneBoundary,
    get_work_zone_manager
)

# Debug 开关: 设置环境变量 G1_DEBUG_VERBOSE=1 开启详细日志
DEBUG_VERBOSE = os.environ.get('G1_DEBUG_VERBOSE', '0') == '1'

def _debug_print(*args, **kwargs):
    """条件性打印，仅在 DEBUG_VERBOSE=True 时输出"""
    if DEBUG_VERBOSE:
        print(*args, **kwargs)


def handlePTS(
    grasp_targets: List[Any],
    place_targets: List[Any],
    h_offset: Optional[HOffset] = None
) -> Tuple[TargetListManager, str]:
    """
    Pose 处理函数
    
    根据文档 B.4:
    1. 按 confidence 将 grasp_Target 降序分配到 glist.Target.gTi
    2. 按数组顺序将 place_Target 分配到 plist.Target
    3. 对 glist.Target.gTi 进行对称处理 -> gTSys
    4. 对 glist 和 plist 进行 offset 处理
    5. 将对称点融合进目标点 -> gTall, gOall
    
    Args:
        grasp_targets: GraspTarget[] 来自 Interface
        place_targets: PlaceTarget[] 来自 Interface
        h_offset: 偏移参数
        
    Returns:
        (TargetListManager 实例, 状态信息)
    """
    manager = TargetListManager(h_offset)
    
    # 检查输入
    if not grasp_targets:
        return manager, "ERROR: No grasp targets provided"
    
    if not place_targets:
        return manager, "ERROR: No place targets provided"
    
    # 检查每个目标是否包含必要信息
    for i, target in enumerate(grasp_targets):
        if not _validate_grasp_target(target):
            return manager, f"ERROR: Invalid grasp target at index {i}"
    
    for i, target in enumerate(place_targets):
        if not _validate_place_target(target):
            return manager, f"ERROR: Invalid place target at index {i}"
    
    # 处理抓取目标 (排序、对称、offset)
    manager.process_grasp_targets(grasp_targets)
    
    # 处理放置目标 (保持顺序、offset)
    # NOTE: Interface 层已确保 grasp_Target[] 和 place_Target[] 1:1 对应
    # 每个 place_Target 已包含正确的 object_id，无需额外关联
    manager.process_place_targets(place_targets)
    
    return manager, "OK"


def _validate_grasp_target(target: Any) -> bool:
    """验证 GraspTarget 是否包含必要信息"""
    try:
        if hasattr(target, 'grasp_pose'):
            # ROS 消息格式
            return (target.grasp_pose is not None and 
                    target.object_info is not None)
        elif isinstance(target, dict):
            # dict 格式
            return ('grasp_pose' in target and 
                    'object_info' in target)
        return False
    except Exception:
        return False


def _validate_place_target(target: Any) -> bool:
    """验证 PlaceTarget 是否包含必要信息"""
    try:
        if hasattr(target, 'place_pose'):
            # ROS 消息格式
            return (target.place_pose is not None and 
                    target.object_info is not None)
        elif isinstance(target, dict):
            # dict 格式
            return ('place_pose' in target and 
                    'object_info' in target)
        return False
    except Exception:
        return False


def assignedPTS(
    manager: TargetListManager,
    work_zone_manager: Optional[WorkZoneManager] = None
) -> Tuple[WorkZoneManager, str]:
    """
    Pose 分配函数
    
    核心逻辑:
    1. 先根据 original grasp 点位置确定每个物体的 grasp_zone
    2. 再根据 place 点位置确定每个物体的 place_zone
    3. 如果 grasp_zone != place_zone (跨区)，则放到 SWITCH zone
    4. 如果任一点 OOB，则整个物体都放到 OOB zone
    5. 同一物体的所有点 (target, symmetric, offset) 都在同一 zone
    
    Args:
        manager: TargetListManager 实例 (来自 handlePTS)
        work_zone_manager: WorkZoneManager 实例 (默认使用全局)
        
    Returns:
        (WorkZoneManager 实例, 状态信息)
    """
    wz = work_zone_manager or get_work_zone_manager()
    
    _debug_print(f"[DEBUG assignedPTS] wz instance id={id(wz)}")
    
    # 清空之前的分配
    wz.clear_all_zones()
    
    # ==================== Step 1: 确定每个物体的最终 zone ====================
    
    # 收集每个物体的 grasp 和 place 位置信息
    # 使用 gTi (original) 来确定 zone，不用 gTall
    object_grasp_zone: Dict[int, ZoneType] = {}
    object_place_zone: Dict[int, ZoneType] = {}
    
    print("=" * 60)
    _debug_print(f"[DEBUG assignedPTS] START - gTi count: {len(manager.glist.gTi)}, plist count: {len(manager.plist.target)}")
    _debug_print(f"[DEBUG assignedPTS] Boundary: y_left={wz.boundary.y_left}, y_right={wz.boundary.y_right}")
    
    # 根据 original grasp 点确定 grasp zone
    for item in manager.glist.gTi:
        obj_id = item.get_object_id()
        pose_stamped = item.get_pose_stamped()
        zone_type = wz.classify_pose_stamped(pose_stamped)
        object_grasp_zone[obj_id] = zone_type
        
        pos = pose_stamped.pose.position
        _debug_print(f"[DEBUG assignedPTS] grasp: obj_id={obj_id}, pos=({pos.x:.3f}, {pos.y:.3f}, {pos.z:.3f}) -> {zone_type.value}")
    
    # 根据 place 点确定 place zone
    for item in manager.plist.target:
        obj_id = item.get_object_id()
        pose_stamped = item.get_pose_stamped()
        zone_type, status = wz.classify_place_pose_stamped(pose_stamped)
        
        if status != "OK":
            return wz, f"ERROR: {status} (object_id={obj_id})"
        
        object_place_zone[obj_id] = zone_type
        
        pos = pose_stamped.pose.position
        _debug_print(f"[DEBUG assignedPTS] place: obj_id={obj_id}, pos=({pos.x:.3f}, {pos.y:.3f}, {pos.z:.3f}) -> {zone_type.value}")
    
    # ==================== Step 2: 决定最终 zone ====================
    
    object_final_zone: Dict[int, ZoneType] = {}
    oob_count = 0
    switch_count = 0
    
    # 遍历所有物体
    all_object_ids = set(object_grasp_zone.keys()) | set(object_place_zone.keys())
    
    for obj_id in all_object_ids:
        grasp_zone = object_grasp_zone.get(obj_id)
        place_zone = object_place_zone.get(obj_id)
        
        # 检查是否缺少配对
        if grasp_zone is None or place_zone is None:
            print(f"[WARN assignedPTS] obj_id={obj_id}: missing pair (grasp={grasp_zone}, place={place_zone})")
            # 缺少配对的点暂时不处理，后续 IK 会失败
            if grasp_zone:
                object_final_zone[obj_id] = grasp_zone
            elif place_zone:
                object_final_zone[obj_id] = place_zone
            continue
        
        # 如果任一点 OOB，整个物体都 OOB
        if grasp_zone == ZoneType.OUT_OF_BOUNDARY or place_zone == ZoneType.OUT_OF_BOUNDARY:
            object_final_zone[obj_id] = ZoneType.OUT_OF_BOUNDARY
            oob_count += 1
            _debug_print(f"[DEBUG assignedPTS] obj_id={obj_id}: OOB (grasp={grasp_zone.value}, place={place_zone.value})")
            continue
        
        # 检查是否跨区
        match, reason = wz.check_grasp_place_zone_match(grasp_zone, place_zone)
        
        if not match and "cross_zone" in reason:
            # 跨区 -> SWITCH
            object_final_zone[obj_id] = ZoneType.SWITCH
            switch_count += 1
            _debug_print(f"[DEBUG assignedPTS] obj_id={obj_id}: SWITCH ({reason})")
        else:
            # 同区或 SHARED 兼容
            # 优先使用 grasp_zone (除非是 SHARED)
            if grasp_zone == ZoneType.SHARED:
                object_final_zone[obj_id] = place_zone
            else:
                object_final_zone[obj_id] = grasp_zone
            _debug_print(f"[DEBUG assignedPTS] obj_id={obj_id}: {object_final_zone[obj_id].value}")
    
    _debug_print(f"[DEBUG assignedPTS] Final zones: {object_final_zone}")
    print("=" * 60)
    
    # ==================== Step 3: 分配所有点到对应 zone ====================
    
    # 分配 glist_target (gTall: original + symmetric 交叉)
    for item in manager.glist.gTall:
        obj_id = item.get_object_id()
        zone = object_final_zone.get(obj_id, ZoneType.OUT_OF_BOUNDARY)
        wz.add_grasp_target(item, zone)
    
    # 分配 glist_offset (gOall)
    for item in manager.glist.gOall:
        obj_id = item.get_object_id()
        zone = object_final_zone.get(obj_id, ZoneType.OUT_OF_BOUNDARY)
        wz.add_grasp_offset(item, zone)
    
    # 分配 plist_target
    for item in manager.plist.target:
        obj_id = item.get_object_id()
        zone = object_final_zone.get(obj_id, ZoneType.OUT_OF_BOUNDARY)
        wz.add_place_target(item, zone)
    
    # 分配 plist_offset
    for item in manager.plist.offset:
        obj_id = item.get_object_id()
        zone = object_final_zone.get(obj_id, ZoneType.OUT_OF_BOUNDARY)
        wz.add_place_offset(item, zone)
    
    # 生成状态信息
    summary = wz.get_zone_summary()
    status = (f"OK: left_g={summary['left_grasp']}, right_g={summary['right_grasp']}, "
              f"shared_g={summary['shared_grasp']}, oob={oob_count}, switch={switch_count}")
    
    return wz, status


def reorder_by_ik_cost(
    wz: WorkZoneManager,
    zone_type: ZoneType,
    ik_sorted_results: List[Any]
) -> None:
    """
    根据 IK 代价重新排序指定区域的点，并过滤失败的变体
    
    Drop-off 逻辑 (每个 variant 独立评估):
    1. 对于每个 object_id，检查每个 variant (original/symmetric) 的成功状态
    2. 一个 variant 成功的条件: grasp_{variant} 成功 AND place 成功
    3. 只保留成功的 variant
    4. 如果所有 variant 都失败，移动到 double_check
    
    Args:
        wz: WorkZoneManager
        zone_type: 要排序的区域
        ik_sorted_results: ObjectIKSorted[] 来自 Executor (包含 Grasp + Place 结果)
    """
    zone_data = wz.get_zone(zone_type)
    
    # ============================================================
    # Step 1: 解析 IK 结果，按 object_id 和 action_type 分组
    # ============================================================
    # 结构: {obj_id: {'grasp': {variant: result}, 'place': result}}
    ik_by_object: Dict[int, Dict[str, Any]] = {}
    
    for result in ik_sorted_results:
        obj_id = result.object_info.object_id
        action_type = getattr(result.action_comp, 'type', '').upper() if hasattr(result, 'action_comp') else ''
        
        if obj_id not in ik_by_object:
            ik_by_object[obj_id] = {'grasp': {}, 'place': None}
        
        if action_type == 'GRASP':
            # Grasp 结果包含选中的 variant 信息
            if result.ik_success:
                # 处理空字符串情况: 如果 variant 为空，使用 'original' 作为默认值
                target_variant = getattr(result, 'grasp_target_variant', '') or 'original'
                offset_variant = getattr(result, 'grasp_offset_variant', '') or 'original'
                # 存储成功的 grasp 结果
                ik_by_object[obj_id]['grasp'][target_variant] = {
                    'success': True,
                    'cost': result.sort_cost,
                    'target_variant': target_variant,
                    'offset_variant': offset_variant
                }
        elif action_type == 'PLACE':
            # Place 结果 (每个 object 只有一个 place)
            ik_by_object[obj_id]['place'] = result.ik_success
    
    # ============================================================
    # Step 2: 确定每个 object 的成功 variant
    # 条件: grasp_{variant} 成功 AND place 成功
    # ============================================================
    # 结构: {obj_id: {'cost': float, 'target_variant': str, 'offset_variant': str}}
    successful_objects: Dict[int, Dict[str, Any]] = {}
    failed_obj_ids: List[int] = []
    
    for obj_id, data in ik_by_object.items():
        place_ok = data['place'] is True
        grasp_results = data['grasp']
        
        # 找到成功的 variant (grasp 成功 + place 成功)
        best_variant = None
        best_cost = float('inf')
        
        for variant, grasp_info in grasp_results.items():
            if grasp_info['success'] and place_ok:
                if grasp_info['cost'] < best_cost:
                    best_cost = grasp_info['cost']
                    best_variant = grasp_info
        
        if best_variant:
            successful_objects[obj_id] = {
                'cost': best_variant['cost'],
                'target_variant': best_variant['target_variant'],
                'offset_variant': best_variant['offset_variant']
            }
        else:
            # 所有 variant 都失败
            failed_obj_ids.append(obj_id)
    
    # ============================================================
    # Step 3: 移动失败的物体到 double_check
    # ============================================================
    for obj_id in failed_obj_ids:
        wz.move_to_double_check(zone_type, obj_id)
    
    # ============================================================
    # Step 4: 过滤 glist，只保留成功 variant 的项目
    # ============================================================
    def filter_by_variant(items: List[Any], variant_key: str) -> List[Any]:
        """过滤列表，只保留成功的 variant"""
        filtered = []
        for item in items:
            obj_id = item.get_object_id()
            
            # 如果该物体失败，跳过
            if obj_id not in successful_objects:
                continue
            
            item_source = getattr(item, 'source', 'original')
            selected_variant = successful_objects[obj_id].get(variant_key, 'original')
            
            # 只保留成功的 variant
            if item_source == selected_variant:
                filtered.append(item)
        
        return filtered
    
    # 过滤 glist_target (使用 target_variant)
    zone_data.glist_target = filter_by_variant(zone_data.glist_target, 'target_variant')
    
    # 过滤 glist_offset (使用 offset_variant)
    zone_data.glist_offset = filter_by_variant(zone_data.glist_offset, 'offset_variant')
    
    # plist 没有 symmetric，过滤掉失败的物体
    zone_data.plist_target = [
        item for item in zone_data.plist_target 
        if item.get_object_id() in successful_objects
    ]
    zone_data.plist_offset = [
        item for item in zone_data.plist_offset 
        if item.get_object_id() in successful_objects
    ]
    
    # ============================================================
    # Step 5: 按 IK 代价排序
    # ============================================================
    sort_key = lambda x: successful_objects.get(x.get_object_id(), {}).get('cost', float('inf'))
    zone_data.glist_target.sort(key=sort_key)
    zone_data.glist_offset.sort(key=sort_key)
    zone_data.plist_target.sort(key=sort_key)
    zone_data.plist_offset.sort(key=sort_key)
    zone_data.plist_target.sort(key=sort_key)
    zone_data.plist_offset.sort(key=sort_key)
