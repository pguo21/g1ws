"""
g1_strategy.utils.work_zone
===========================

工作区管理模块

根据架构设计文档定义 (高层-任务决策层g1_strategy_task.md V1.6 A.2):
- workZone.left(): Zone_L 左臂独占区, Y_max > Y > Y_L
- workZone.right(): Zone_R 右臂独占区, Y_min < Y < Y_R
- workZone.shared(): Zone_S 中间混合区, Y_R < Y < Y_L
- workZone.outofBoundary(): Zone_OOB 超过工作区
- workZone.doubleCheck(): Zone_DC 求解/规划失败存放区
- workZone.switch(): Zone_SW 需要另一条手臂处理

缓存区:
- LR_cache(): 左右臂缓存 (Stage 执行完后清零)
- shared_cache(): 共享区缓存 (Stage 执行完后清零)

Debug 控制:
- 设置环境变量 G1_DEBUG_VERBOSE=1 开启详细日志
"""

from typing import Dict, List, Any, Optional, Tuple
from dataclasses import dataclass, field
from geometry_msgs.msg import Pose, Point, PoseStamped
from enum import Enum
import os

# Debug 开关: 设置环境变量 G1_DEBUG_VERBOSE=1 开启详细日志
DEBUG_VERBOSE = os.environ.get('G1_DEBUG_VERBOSE', '0') == '1'

def _debug_print(*args, **kwargs):
    """条件性打印，仅在 DEBUG_VERBOSE=True 时输出"""
    if DEBUG_VERBOSE:
        print(*args, **kwargs)


class ZoneType(Enum):
    """工作区类型枚举"""
    LEFT = "left"
    RIGHT = "right"
    SHARED = "shared"
    OUT_OF_BOUNDARY = "out_of_boundary"
    DOUBLE_CHECK = "double_check"
    SWITCH = "switch"


@dataclass
class ZoneBoundary:
    """工作区边界定义
    
    参考文档 A.2 定义:
    - 基于基座坐标系 (torso_link) Y 轴划分
    - Y_L: 左臂区域右边界
    - Y_R: 右臂区域左边界
    """
    # X 轴范围 (前后方向)
    x_min: float = 0.0    # 机身前方
    x_max: float = 3.5    # 最大前伸
    
    # Y 轴范围 (左右方向)
    y_min: float = -3.5   # 右侧最大
    y_max: float = 3.5    # 左侧最大
    
    # Z 轴范围 (上下方向)
    z_min: float = -2.0    # 最低高度
    z_max: float = 5.0    # 最高高度
    
    # Y 轴分区阈值
    y_left: float = 0.1   # Y > y_left 属于左臂区
    y_right: float = -0.1 # Y < y_right 属于右臂区
    # y_right < Y < y_left 属于共享区


@dataclass
class ZoneData:
    """单个工作区的数据
    
    包含该区域的 glist 和 plist
    """
    glist_target: List[Any] = field(default_factory=list)   # 原始抓取点
    glist_offset: List[Any] = field(default_factory=list)   # 偏移后抓取点
    plist_target: List[Any] = field(default_factory=list)   # 原始放置点
    plist_offset: List[Any] = field(default_factory=list)   # 偏移后放置点
    
    # IK 排序结果 (来自 Executor)
    ik_sorted_results: List[Any] = field(default_factory=list)
    
    # plan_msg 列表 (来自 Executor)
    plan_msg_list: List[Any] = field(default_factory=list)
    
    def clear(self) -> None:
        """清空所有数据"""
        self.glist_target.clear()
        self.glist_offset.clear()
        self.plist_target.clear()
        self.plist_offset.clear()
        self.ik_sorted_results.clear()
        self.plan_msg_list.clear()
    
    def is_empty(self) -> bool:
        """检查是否为空"""
        return (len(self.glist_target) == 0 and 
                len(self.plist_target) == 0)


class WorkZoneManager:
    """
    工作区管理器
    
    负责:
    1. 判断点属于哪个工作区 (classify_point)
    2. 管理各区域的 glist/plist
    3. 缓存管理 (LR_cache, shared_cache)
    4. 可达性预检查 (check_boundary)
    
    文档参考: 高层-任务决策层g1_strategy_task.md V1.6 A.2, B.5
    """
    
    def __init__(self, boundary: Optional[ZoneBoundary] = None):
        """初始化工作区管理器
        
        Args:
            boundary: 工作区边界定义，默认使用 ZoneBoundary()
        """
        self.boundary = boundary or ZoneBoundary()
        
        # 各工作区数据
        self._zones: Dict[ZoneType, ZoneData] = {
            ZoneType.LEFT: ZoneData(),
            ZoneType.RIGHT: ZoneData(),
            ZoneType.SHARED: ZoneData(),
            ZoneType.OUT_OF_BOUNDARY: ZoneData(),
            ZoneType.DOUBLE_CHECK: ZoneData(),
            ZoneType.SWITCH: ZoneData(),
        }
        
        # 执行缓存 (Stage 执行期间使用)
        self._lr_cache: Dict[str, List[Any]] = {"left": [], "right": []}
        self._shared_cache: List[Any] = []
    
    # ==================== 核心分类函数 ====================
    
    def classify_point(self, point: Point) -> ZoneType:
        """
        判断点属于哪个工作区
        
        根据文档 B.5 assignedPTS() 硬约束:
        1. 先检查是否超出 X/Y/Z 边界 -> OUT_OF_BOUNDARY
        2. 根据 Y 值判断 LEFT/RIGHT/SHARED
        
        Args:
            point: 待判断的点 (geometry_msgs/Point)
            
        Returns:
            工作区类型 (ZoneType)
        """
        b = self.boundary
        
        # 硬约束: 机器人几何边界检查
        if (point.x < b.x_min or point.x > b.x_max or
            point.y < b.y_min or point.y > b.y_max or
            point.z < b.z_min or point.z > b.z_max):
            return ZoneType.OUT_OF_BOUNDARY
        
        # Y 轴分区
        if point.y > b.y_left:
            return ZoneType.LEFT
        elif point.y < b.y_right:
            return ZoneType.RIGHT
        else:
            return ZoneType.SHARED
    
    def classify_pose(self, pose: Pose) -> ZoneType:
        """
        判断 Pose 属于哪个工作区
        
        Args:
            pose: 待判断的姿态
            
        Returns:
            工作区类型
        """
        return self.classify_point(pose.position)
    
    def classify_pose_stamped(self, pose_stamped: PoseStamped) -> ZoneType:
        """
        判断 PoseStamped 属于哪个工作区
        
        Args:
            pose_stamped: 待判断的姿态 (带 header)
            
        Returns:
            工作区类型
        """
        return self.classify_point(pose_stamped.pose.position)
    
    def classify_place_point(self, point: Point) -> Tuple[ZoneType, str]:
        """
        判断放置点属于哪个工作区
        
        Place 点的分区规则（当前版本）：
        - 只有 LEFT 和 RIGHT 两个区域
        - Y > 0 → LEFT
        - Y < 0 → RIGHT
        - Y = 0 → 错误（Interface 层应提前检查）
        - SHARED zone 为预留功能，当前不启用
        
        Args:
            point: 待判断的点
            
        Returns:
            (工作区类型, 状态信息)
            - 正常: (ZoneType.LEFT/RIGHT, "OK")
            - Y=0: (None, "ERROR: Place point Y=0 is not allowed")
            - 超界: (ZoneType.OUT_OF_BOUNDARY, "OK")
        """
        b = self.boundary
        
        # 硬约束: 机器人几何边界检查
        if (point.x < b.x_min or point.x > b.x_max or
            point.y < b.y_min or point.y > b.y_max or
            point.z < b.z_min or point.z > b.z_max):
            return ZoneType.OUT_OF_BOUNDARY, "OK"
        
        # Place 点只分 LEFT/RIGHT，不使用 SHARED
        # Y > 0 归为 LEFT，Y = 0 直接报错，目前设计不允许
        if point.y > 0:
            return ZoneType.LEFT, "OK"
        elif point.y < 0:
            return ZoneType.RIGHT, "OK"
        else:
            # Y = 0 不允许
            return None, "ERROR: Place point Y=0 is not allowed"    
        
    def classify_place_pose_stamped(self, pose_stamped: PoseStamped) -> Tuple[ZoneType, str]:
        """
        判断放置点 PoseStamped 属于哪个工作区
        
        Args:
            pose_stamped: 待判断的姿态
            
        Returns:
            (工作区类型, 状态信息)
        """
        return self.classify_place_point(pose_stamped.pose.position)
    
    # ==================== 工作区数据访问 ====================
    
    def left(self) -> ZoneData:
        """获取左臂区域数据"""
        return self._zones[ZoneType.LEFT]
    
    def right(self) -> ZoneData:
        """获取右臂区域数据"""
        return self._zones[ZoneType.RIGHT]
    
    def shared(self) -> ZoneData:
        """获取共享区域数据"""
        return self._zones[ZoneType.SHARED]
    
    def out_of_boundary(self) -> ZoneData:
        """获取超界区域数据"""
        return self._zones[ZoneType.OUT_OF_BOUNDARY]
    
    def double_check(self) -> ZoneData:
        """获取待检查区域数据"""
        return self._zones[ZoneType.DOUBLE_CHECK]
    
    def switch(self) -> ZoneData:
        """获取切换区域数据"""
        return self._zones[ZoneType.SWITCH]
    
    def get_zone(self, zone_type: ZoneType) -> ZoneData:
        """根据类型获取工作区数据"""
        return self._zones[zone_type]
    
    # ==================== 点添加函数 ====================
    
    def add_grasp_target(self, target: Any, zone_type: Optional[ZoneType] = None) -> ZoneType:
        """
        添加抓取目标点到对应工作区
        
        Args:
            target: 抓取目标 (包含 grasp_pose.graspPose_stamped)
            zone_type: 指定工作区 (None 则自动分类)
            
        Returns:
            实际添加到的工作区类型
        """
        if zone_type is None:
            # 从 target 提取位置进行分类
            pose_stamped = self._extract_pose_stamped(target, "grasp")
            zone_type = self.classify_pose_stamped(pose_stamped)
        
        # [DEBUG] 打印添加前后的状态
        before_len = len(self._zones[zone_type].glist_target)
        self._zones[zone_type].glist_target.append(target)
        after_len = len(self._zones[zone_type].glist_target)
        _debug_print(f"[DEBUG add_grasp_target] zone={zone_type.value}, before={before_len}, after={after_len}, wz_id={id(self)}")
        
        return zone_type
    
    def add_grasp_offset(self, target: Any, zone_type: ZoneType) -> None:
        """添加偏移后的抓取目标到指定工作区"""
        self._zones[zone_type].glist_offset.append(target)
    
    def add_place_target(self, target: Any, zone_type: Optional[ZoneType] = None) -> ZoneType:
        """
        添加放置目标点到对应工作区
        
        Args:
            target: 放置目标 (包含 place_pose.placePose_stamped)
            zone_type: 指定工作区 (None 则自动分类)
            
        Returns:
            实际添加到的工作区类型
        """
        if zone_type is None:
            pose_stamped = self._extract_pose_stamped(target, "place")
            zone_type = self.classify_pose_stamped(pose_stamped)
        
        self._zones[zone_type].plist_target.append(target)
        return zone_type
    
    def add_place_offset(self, target: Any, zone_type: ZoneType) -> None:
        """添加偏移后的放置目标到指定工作区"""
        self._zones[zone_type].plist_offset.append(target)
    
    def _extract_pose_stamped(self, target: Any, target_type: str) -> PoseStamped:
        """从目标中提取 PoseStamped
        
        Args:
            target: GraspTarget 或 PlaceTarget (ROS msg 或 dict)
            target_type: "grasp" 或 "place"
        """
        if isinstance(target, dict):
            # dict 格式
            if target_type == "grasp":
                return target.get('grasp_pose', {}).get('grasp_pose_stamped', PoseStamped())
            else:
                return target.get('place_pose', {}).get('place_pose_stamped', PoseStamped())
        else:
            # ROS 消息格式
            if target_type == "grasp":
                return target.grasp_pose.grasp_pose_stamped
            else:
                return target.place_pose.place_pose_stamped
    
    # ==================== 可达性检查 ====================
    
    def check_reachability(self, pose: Pose, arm: str) -> Tuple[bool, str]:
        """
        检查指定臂能否到达该姿态 (简单边界检查)
        
        注意: 这只是基于几何边界的预检查
        真正的运动学可达性需要 IK 求解
        
        Args:
            pose: 目标姿态
            arm: "left" 或 "right"
            
        Returns:
            (是否可达, 原因说明)
        """
        zone = self.classify_pose(pose)
        
        if zone == ZoneType.OUT_OF_BOUNDARY:
            return False, "out_of_boundary"
        
        if arm == "left":
            if zone == ZoneType.RIGHT:
                return False, "left_arm_cannot_reach_right_zone"
            return True, "reachable"
        
        elif arm == "right":
            if zone == ZoneType.LEFT:
                return False, "right_arm_cannot_reach_left_zone"
            return True, "reachable"
        
        return False, f"unknown_arm: {arm}"
    
    # ==================== 跨区检查 ====================
    
    def check_grasp_place_zone_match(
        self,
        grasp_zone: ZoneType,
        place_zone: ZoneType
    ) -> Tuple[bool, str]:
        """
        检查抓取点和放置点是否在同一手臂可达范围内
        
        根据文档 B.5:
        - 如果在同一 work zone，return True
        - 如果不在同一 work zone，检查是否跨越可达边界
        
        Args:
            grasp_zone: 抓取点所在区域
            place_zone: 放置点所在区域
            
        Returns:
            (是否匹配, 原因说明)
        """
        # 同区域总是匹配
        if grasp_zone == place_zone:
            return True, "same_zone"
        
        # 左右区域互相不可达
        if (grasp_zone == ZoneType.LEFT and place_zone == ZoneType.RIGHT):
            return False, "cross_zone: left_to_right"
        if (grasp_zone == ZoneType.RIGHT and place_zone == ZoneType.LEFT):
            return False, "cross_zone: right_to_left"
        
        # SHARED 区域与 LEFT/RIGHT 可能可达
        if grasp_zone == ZoneType.SHARED or place_zone == ZoneType.SHARED:
            return True, "shared_zone_involved"
        
        return False, "unknown_zone_combination"
    
    # ==================== 缓存操作 ====================
    
    def LR_cache(self, arm: str) -> List[Any]:
        """获取左右臂执行缓存
        
        Args:
            arm: "left" 或 "right"
        """
        return self._lr_cache.get(arm, [])
    
    def add_to_LR_cache(self, arm: str, item: Any) -> None:
        """添加到左右臂缓存"""
        if arm in self._lr_cache:
            self._lr_cache[arm].append(item)
    
    def shared_cache(self) -> List[Any]:
        """获取共享区执行缓存"""
        return self._shared_cache
    
    def add_to_shared_cache(self, item: Any) -> None:
        """添加到共享区缓存"""
        self._shared_cache.append(item)
    
    def clear_LR_cache(self) -> None:
        """清空左右臂缓存"""
        self._lr_cache = {"left": [], "right": []}
    
    def clear_shared_cache(self) -> None:
        """清空共享区缓存"""
        self._shared_cache.clear()
    
    def clear_all_caches(self) -> None:
        """清空所有执行缓存"""
        self.clear_LR_cache()
        self.clear_shared_cache()
    
    # ==================== 全局操作 ====================
    
    def clear_all_zones(self) -> None:
        """清空所有工作区数据"""
        for zone_data in self._zones.values():
            zone_data.clear()
    
    def clear_all(self) -> None:
        """清空所有数据 (工作区 + 缓存)"""
        self.clear_all_zones()
        self.clear_all_caches()
    
    def get_zone_summary(self) -> Dict[str, int]:
        """获取各区域点数统计"""
        summary = {
            "left_grasp": len(self._zones[ZoneType.LEFT].glist_target),
            "left_place": len(self._zones[ZoneType.LEFT].plist_target),
            "right_grasp": len(self._zones[ZoneType.RIGHT].glist_target),
            "right_place": len(self._zones[ZoneType.RIGHT].plist_target),
            "shared_grasp": len(self._zones[ZoneType.SHARED].glist_target),
            "shared_place": len(self._zones[ZoneType.SHARED].plist_target),
            "oob_grasp": len(self._zones[ZoneType.OUT_OF_BOUNDARY].glist_target),
            "oob_place": len(self._zones[ZoneType.OUT_OF_BOUNDARY].plist_target),
            "switch_grasp": len(self._zones[ZoneType.SWITCH].glist_target),
            "switch_place": len(self._zones[ZoneType.SWITCH].plist_target),
            "double_check_grasp": len(self._zones[ZoneType.DOUBLE_CHECK].glist_target),
            "double_check_place": len(self._zones[ZoneType.DOUBLE_CHECK].plist_target),
        }
        _debug_print(f"[DEBUG get_zone_summary] wz_id={id(self)}, summary={summary}")
        return summary
    
    def move_item_between_zones(
        self, 
        source_zone: ZoneType, 
        target_zone: ZoneType, 
        object_id: int
    ) -> bool:
        """
        将指定物体从源区域移动到目标区域
        (同时移动所有相关的 grasp/place target/offset, 包括 original 和 symmetric)
        
        Args:
            source_zone: 源区域
            target_zone: 目标区域  
            object_id: 物体 ID
            
        Returns:
            是否成功移动
        """
        src_data = self._zones[source_zone]
        dst_data = self._zones[target_zone]
        
        found = False
        
        # 1. 移动所有 Grasp Target (可能有 original + symmetric)
        items_to_move = [item for item in src_data.glist_target 
                         if self._get_object_id(item) == object_id]
        if items_to_move:
            found = True
            for item in items_to_move:
                src_data.glist_target.remove(item)
                dst_data.glist_target.append(item)
        
        # 2. 移动所有 Grasp Offset (可能有 original + symmetric)
        items_to_move = [item for item in src_data.glist_offset 
                         if self._get_object_id(item) == object_id]
        for item in items_to_move:
            src_data.glist_offset.remove(item)
            dst_data.glist_offset.append(item)
                
        # 3. 移动 Place Target
        items_to_move = [item for item in src_data.plist_target 
                         if self._get_object_id(item) == object_id]
        for item in items_to_move:
            src_data.plist_target.remove(item)
            dst_data.plist_target.append(item)
                
        # 4. 移动 Place Offset
        items_to_move = [item for item in src_data.plist_offset 
                         if self._get_object_id(item) == object_id]
        for item in items_to_move:
            src_data.plist_offset.remove(item)
            dst_data.plist_offset.append(item)
                
        return found
    
    def move_object_to_zone(
        self,
        source_zone: ZoneType,
        target_zone: ZoneType,
        object_id: int
    ) -> bool:
        """
        将指定物体的所有点从源区域移动到目标区域
        (别名，与 move_item_between_zones 相同)
        """
        return self.move_item_between_zones(source_zone, target_zone, object_id)

    def move_to_double_check(self, zone_type: ZoneType, object_id: int) -> bool:
        """
        将指定物体从当前区域移动到 double_check 区域
        
        用于 IK 求解或规划失败的点
        
        Args:
            zone_type: 原始区域
            object_id: 物体 ID
            
        Returns:
            是否成功移动
        """
        return self.move_item_between_zones(zone_type, ZoneType.DOUBLE_CHECK, object_id)
    
    def _get_object_id(self, target: Any) -> int:
        """从目标中提取 object_id"""
        if isinstance(target, dict):
            return target.get('object_info', {}).get('object_id', -1)
        else:
            return target.object_info.object_id


# ==================== 全局单例 ====================

_work_zone_manager: Optional[WorkZoneManager] = None


def get_work_zone_manager() -> WorkZoneManager:
    """获取全局 WorkZoneManager 实例"""
    global _work_zone_manager
    if _work_zone_manager is None:
        _work_zone_manager = WorkZoneManager()
    return _work_zone_manager


def reset_work_zone_manager(boundary: Optional[ZoneBoundary] = None) -> WorkZoneManager:
    """重置全局 WorkZoneManager 实例"""
    global _work_zone_manager
    _work_zone_manager = WorkZoneManager(boundary)
    return _work_zone_manager
