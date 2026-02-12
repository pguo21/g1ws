"""
g1_strategy.utils.target_lists
==============================

抓取/放置目标列表管理模块

根据架构设计文档定义 (高层-任务决策层g1_strategy_task.md V1.6 A.1):
- glist(Target[], Offset[]): 抓取目标列表
  - gTi[]: 最初的抓取list
  - gTSys[]: Pose对称后的抓取list
  - gTall[]: 抓取点融合 (gTi + gTSys 交叉排列)
  - gOi[], gOSys[], gOall[]: offset 后的对应列表
  
- plist(Target[], Offset[]): 放置目标列表
  - Target[]: 原始放置list
  - Offset[]: offset后的放置list

- h_offset<grasp, place>: offset 参数
"""

from typing import Dict, List, Any, Optional, Tuple
from dataclasses import dataclass, field
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion

from .pose_ops import listSys_stamped, offsetPose_stamped


def _dict_to_pose_stamped(data: Any) -> PoseStamped:
    """
    将各种格式转换为 PoseStamped 对象
    
    Args:
        data: 可以是 PoseStamped、Pose 或 dict
        
    Returns:
        PoseStamped 对象
    """
    if isinstance(data, PoseStamped):
        return data
    
    pose_stamped = PoseStamped()
    
    if isinstance(data, Pose):
        pose_stamped.pose = data
        return pose_stamped
    
    if isinstance(data, dict):
        # 处理 dict 格式
        pose_stamped.header.frame_id = data.get('frame_id', 'torso_link')
        
        # position
        position = data.get('position', {})
        if isinstance(position, Point):
            pose_stamped.pose.position = position
        else:
            pose_stamped.pose.position.x = float(position.get('x', 0.0))
            pose_stamped.pose.position.y = float(position.get('y', 0.0))
            pose_stamped.pose.position.z = float(position.get('z', 0.0))
        
        # orientation
        orientation = data.get('orientation', {})
        if isinstance(orientation, Quaternion):
            pose_stamped.pose.orientation = orientation
        else:
            pose_stamped.pose.orientation.x = float(orientation.get('x', 0.0))
            pose_stamped.pose.orientation.y = float(orientation.get('y', 0.0))
            pose_stamped.pose.orientation.z = float(orientation.get('z', 0.0))
            pose_stamped.pose.orientation.w = float(orientation.get('w', 1.0))
        
        return pose_stamped
    
    # 未知格式，返回空的 PoseStamped
    return pose_stamped


@dataclass
class HOffset:
    """偏移参数
    
    根据文档 A.1:
    - grasp: 抓取点偏移量 (默认 0.01m = 10mm)
    - place: 放置点偏移量 (默认 0.01m = 10mm)
    """
    grasp: float = 0.01  # 10mm
    place: float = 0.01  # 10mm


@dataclass 
class GraspTargetItem:
    """单个抓取目标项
    
    包含:
    - header: std_msgs/Header
    - object_info: ObjectInfo<object_id, class>
    - grasp_pose: GraspPose<grasp_pose_stamped, grasp_comp>
    """
    header: Any = None
    object_info: Any = None  # 与 ROS 消息字段名保持一致
    grasp_pose: Any = None
    
    # 元数据
    confidence: float = 0.0
    source: str = "original"  # "original" | "symmetric" | "offset"
    
    @classmethod
    def from_ros_msg(cls, msg: Any) -> 'GraspTargetItem':
        """从 ROS GraspTarget 消息创建"""
        item = cls()
        item.header = msg.header
        item.object_info = msg.object_info
        item.grasp_pose = msg.grasp_pose
        item.confidence = msg.grasp_pose.grasp_comp.confidence
        return item
    
    @classmethod
    def from_dict(cls, d: Dict) -> 'GraspTargetItem':
        """从 dict 创建
        
        支持两种格式：
        1. ROS 消息风格: {grasp_pose: {grasp_pose_stamped: ...}}
        2. 简化风格: {pose_stamped: ...} (来自 pointAssigned)
        """
        item = cls()
        item.header = d.get('header')
        item.object_info = d.get('object_info')
        
        # 支持两种格式: grasp_pose 或直接 pose_stamped
        if 'grasp_pose' in d:
            item.grasp_pose = d.get('grasp_pose')
        elif 'pose_stamped' in d:
            # 简化格式 -> 包装成 grasp_pose 结构
            item.grasp_pose = {
                'grasp_pose_stamped': d.get('pose_stamped')
            }
        else:
            item.grasp_pose = None
            
        item.confidence = d.get('confidence', 0.0)
        return item
    
    def get_pose_stamped(self) -> PoseStamped:
        """获取 PoseStamped (确保返回 PoseStamped 对象，不是 dict)"""
        if self.grasp_pose is None:
            return PoseStamped()
        
        raw_pose = None
        if hasattr(self.grasp_pose, 'grasp_pose_stamped'):
            raw_pose = self.grasp_pose.grasp_pose_stamped
        elif isinstance(self.grasp_pose, dict):
            raw_pose = self.grasp_pose.get('grasp_pose_stamped')
        
        if raw_pose is None:
            return PoseStamped()
        
        # 确保返回 PoseStamped 对象
        return _dict_to_pose_stamped(raw_pose)
    
    def get_object_id(self) -> int:
        """获取 object_id"""
        if hasattr(self.object_info, 'object_id'):
            return self.object_info.object_id
        elif isinstance(self.object_info, dict):
            return self.object_info.get('object_id', -1)
        return -1


@dataclass
class PlaceTargetItem:
    """单个放置目标项
    
    包含:
    - header: std_msgs/Header
    - object_info: ObjectInfo<object_id, class>
    - place_pose: PlacePose<place_pose_stamped, place_comp>
    """
    header: Any = None
    object_info: Any = None  # 与 ROS 消息字段名保持一致
    place_pose: Any = None
    
    # 元数据
    confidence: float = 1.0
    source: str = "original"  # "original" | "symmetric" | "offset"
    
    # 关联的物体 ID 列表 (一个放置点可能对应多个物体)
    associated_object_ids: List[int] = field(default_factory=list)
    
    @classmethod
    def from_ros_msg(cls, msg: Any) -> 'PlaceTargetItem':
        """从 ROS PlaceTarget 消息创建"""
        item = cls()
        item.header = msg.header
        item.object_info = msg.object_info
        item.place_pose = msg.place_pose
        item.confidence = msg.place_pose.place_comp.confidence
        return item
    
    @classmethod
    def from_dict(cls, d: Dict) -> 'PlaceTargetItem':
        """从 dict 创建
        
        支持两种格式：
        1. ROS 消息风格: {place_pose: {place_pose_stamped: ...}}
        2. 简化风格: {pose_stamped: ...} (来自 pointAssigned)
        """
        item = cls()
        item.header = d.get('header')
        item.object_info = d.get('object_info')
        
        # 支持两种格式: place_pose 或直接 pose_stamped
        if 'place_pose' in d:
            item.place_pose = d.get('place_pose')
        elif 'pose_stamped' in d:
            # 简化格式 -> 包装成 place_pose 结构
            item.place_pose = {
                'place_pose_stamped': d.get('pose_stamped')
            }
        else:
            item.place_pose = None
            
        item.confidence = d.get('confidence', 1.0)
        return item
    
    def get_pose_stamped(self) -> PoseStamped:
        """获取 PoseStamped (确保返回 PoseStamped 对象，不是 dict)"""
        if self.place_pose is None:
            return PoseStamped()
        
        raw_pose = None
        if hasattr(self.place_pose, 'place_pose_stamped'):
            raw_pose = self.place_pose.place_pose_stamped
        elif isinstance(self.place_pose, dict):
            raw_pose = self.place_pose.get('place_pose_stamped')
        
        if raw_pose is None:
            return PoseStamped()
        
        # 确保返回 PoseStamped 对象
        return _dict_to_pose_stamped(raw_pose)
    
    def get_object_id(self) -> int:
        """获取 object_id"""
        if hasattr(self.object_info, 'object_id'):
            return self.object_info.object_id
        elif isinstance(self.object_info, dict):
            return self.object_info.get('object_id', -1)
        return -1


class GraspList:
    """
    抓取目标列表管理器
    
    根据文档 A.1 定义:
    - Target(gTi, gTSys, gTall): 目标列表
    - Offset(gOi, gOSys, gOall): 偏移后列表
    """
    
    def __init__(self):
        # Target 列表
        self.gTi: List[GraspTargetItem] = []      # 原始抓取点
        self.gTSys: List[GraspTargetItem] = []    # 对称抓取点
        self.gTall: List[GraspTargetItem] = []    # 融合列表 (交叉排列)
        
        # Offset 列表
        self.gOi: List[GraspTargetItem] = []      # 原始点 offset
        self.gOSys: List[GraspTargetItem] = []    # 对称点 offset
        self.gOall: List[GraspTargetItem] = []    # 融合列表 offset
    
    def clear(self) -> None:
        """清空所有列表"""
        self.gTi.clear()
        self.gTSys.clear()
        self.gTall.clear()
        self.gOi.clear()
        self.gOSys.clear()
        self.gOall.clear()
    
    def add_original(self, item: GraspTargetItem) -> None:
        """添加原始抓取点"""
        item.source = "original"
        self.gTi.append(item)
    
    def generate_symmetric(self) -> None:
        """
        为所有原始点生成对称点
        
        根据文档 B.1 listSys():
        - 对 gTi 中每个点生成 Z 轴 180° 旋转的对称点
        - 对称点的 confidence 继承原始点
        """
        self.gTSys.clear()
        
        for orig_item in self.gTi:
            # 创建对称点
            sym_item = GraspTargetItem()
            sym_item.header = orig_item.header
            sym_item.object_info = orig_item.object_info  # 使用一致的属性名
            sym_item.confidence = orig_item.confidence
            sym_item.source = "symmetric"
            
            # 获取原始 PoseStamped 并进行对称变换
            orig_pose_stamped = orig_item.get_pose_stamped()
            sym_pose_stamped = listSys_stamped(orig_pose_stamped)
            
            # 更新 grasp_pose (需要保持结构一致)
            # 这里简化处理，只更新 pose
            sym_item.grasp_pose = self._create_symmetric_grasp_pose(
                orig_item.grasp_pose, sym_pose_stamped
            )
            
            self.gTSys.append(sym_item)
    
    def _create_symmetric_grasp_pose(self, orig_grasp_pose: Any, sym_pose_stamped: PoseStamped) -> Any:
        """创建对称的 grasp_pose 结构"""
        # 如果是 dict 格式
        if isinstance(orig_grasp_pose, dict):
            return {
                'grasp_pose_stamped': sym_pose_stamped,
                'grasp_comp': orig_grasp_pose.get('grasp_comp', {'confidence': 0.0})
            }
        
        # 如果是 ROS 消息格式，需要导入消息类型
        # 这里返回一个简化的 dict，实际使用时需要转换
        return {
            'grasp_pose_stamped': sym_pose_stamped,
            'grasp_comp': {'confidence': orig_grasp_pose.grasp_comp.confidence if hasattr(orig_grasp_pose, 'grasp_comp') else 0.0}
        }
    
    def merge_to_all(self) -> None:
        """
        将原始点和对称点交叉融合到 gTall
        
        根据文档 B.4:
        - 按 gTi 的排序和物体id
        - 将同一物体id的 Pose 与 gTSys 交叉插入
        - 最终排序: 11223344...
        """
        self.gTall.clear()
        
        for i, orig_item in enumerate(self.gTi):
            # 添加原始点
            self.gTall.append(orig_item)
            
            # 添加对应的对称点 (如果存在)
            if i < len(self.gTSys):
                self.gTall.append(self.gTSys[i])
    
    def generate_offset(self, h_offset: float) -> None:
        """
        为所有点生成 offset 版本
        
        根据文档 B.2 offsetPose():
        - 对 gTi, gTSys 分别生成 offset 版本
        - 然后融合到 gOall
        
        Args:
            h_offset: 偏移量 (米)
        """
        self.gOi.clear()
        self.gOSys.clear()
        self.gOall.clear()
        
        # 生成 gOi (原始点 offset)
        for orig_item in self.gTi:
            offset_item = self._create_offset_item(orig_item, h_offset)
            offset_item.source = "original"  # 保留原始变体标识
            self.gOi.append(offset_item)
        
        # 生成 gOSys (对称点 offset)
        for sym_item in self.gTSys:
            offset_item = self._create_offset_item(sym_item, h_offset)
            offset_item.source = "symmetric"  # 保留对称变体标识
            self.gOSys.append(offset_item)
        
        # 交叉融合到 gOall
        for i in range(max(len(self.gOi), len(self.gOSys))):
            if i < len(self.gOi):
                self.gOall.append(self.gOi[i])
            if i < len(self.gOSys):
                self.gOall.append(self.gOSys[i])
    
    def _create_offset_item(self, item: GraspTargetItem, h_offset: float) -> GraspTargetItem:
        """创建偏移后的 item"""
        offset_item = GraspTargetItem()
        offset_item.header = item.header
        offset_item.object_info = item.object_info  # 使用一致的属性名
        offset_item.confidence = item.confidence
        
        # 计算偏移后的 PoseStamped
        # 注意: 使用 -h_offset, 因为 offset 点是沿接近方向的反方向 (retreat)
        # 对于 top-down 抓取, 末端 Z 轴朝下, -h_offset 使 offset 点在目标上方
        orig_pose_stamped = item.get_pose_stamped()
        offset_pose_stamped = offsetPose_stamped(orig_pose_stamped, -h_offset, "z")
        
        # 创建新的 grasp_pose
        if isinstance(item.grasp_pose, dict):
            offset_item.grasp_pose = {
                'grasp_pose_stamped': offset_pose_stamped,
                'grasp_comp': item.grasp_pose.get('grasp_comp', {'confidence': item.confidence})
            }
        else:
            offset_item.grasp_pose = {
                'grasp_pose_stamped': offset_pose_stamped,
                'grasp_comp': {'confidence': item.confidence}
            }
        
        return offset_item
    
    def sort_by_confidence(self) -> None:
        """按 confidence 降序排列 gTi"""
        self.gTi.sort(key=lambda x: x.confidence, reverse=True)
    
    def get_count(self) -> int:
        """获取原始点数量"""
        return len(self.gTi)
    
    def get_all_count(self) -> int:
        """获取融合后点数量"""
        return len(self.gTall)


class PlaceList:
    """
    放置目标列表管理器
    
    根据文档 A.1 定义 (V3.5 - 支持对称变换):
    - Target 列表:
      - pTi[]: 原始放置点
      - pTSys[]: 对称放置点 (Z 轴 180° 旋转)
      - pTall[]: 融合列表 (交叉排列)
    - Offset 列表:
      - pOi[]: 原始点 offset
      - pOSys[]: 对称点 offset
      - pOall[]: 融合列表 offset
    
    向后兼容: target 和 offset 分别是 pTall 和 pOall 的别名
    """
    
    def __init__(self):
        # Target 列表
        self.pTi: List[PlaceTargetItem] = []      # 原始放置点
        self.pTSys: List[PlaceTargetItem] = []    # 对称放置点
        self.pTall: List[PlaceTargetItem] = []    # 融合列表 (交叉排列)
        
        # Offset 列表
        self.pOi: List[PlaceTargetItem] = []      # 原始点 offset
        self.pOSys: List[PlaceTargetItem] = []    # 对称点 offset
        self.pOall: List[PlaceTargetItem] = []    # 融合列表 offset
    
    @property
    def target(self) -> List[PlaceTargetItem]:
        """向后兼容: target 指向 pTall"""
        return self.pTall
    
    @target.setter
    def target(self, value: List[PlaceTargetItem]) -> None:
        self.pTall = value
    
    @property
    def offset(self) -> List[PlaceTargetItem]:
        """向后兼容: offset 指向 pOall"""
        return self.pOall
    
    @offset.setter
    def offset(self, value: List[PlaceTargetItem]) -> None:
        self.pOall = value
    
    def clear(self) -> None:
        """清空所有列表"""
        self.pTi.clear()
        self.pTSys.clear()
        self.pTall.clear()
        self.pOi.clear()
        self.pOSys.clear()
        self.pOall.clear()
    
    def add_target(self, item: PlaceTargetItem) -> None:
        """添加放置点"""
        item.source = "original"
        self.pTi.append(item)
    
    def generate_symmetric(self) -> None:
        """
        为所有原始点生成对称点 (V3.5)
        
        与 GraspList.generate_symmetric() 逻辑一致:
        - 对 pTi 中每个点生成 Z 轴 180° 旋转的对称点
        - 对称点的 confidence 继承原始点
        """
        self.pTSys.clear()
        
        for orig_item in self.pTi:
            # 创建对称点
            sym_item = PlaceTargetItem()
            sym_item.header = orig_item.header
            sym_item.object_info = orig_item.object_info
            sym_item.confidence = orig_item.confidence
            sym_item.source = "symmetric"
            sym_item.associated_object_ids = orig_item.associated_object_ids.copy()
            
            # 获取原始 PoseStamped 并进行对称变换
            orig_pose_stamped = orig_item.get_pose_stamped()
            sym_pose_stamped = listSys_stamped(orig_pose_stamped)
            
            # 更新 place_pose
            sym_item.place_pose = self._create_symmetric_place_pose(
                orig_item.place_pose, sym_pose_stamped
            )
            
            self.pTSys.append(sym_item)
    
    def _create_symmetric_place_pose(self, orig_place_pose: Any, sym_pose_stamped: PoseStamped) -> Any:
        """创建对称的 place_pose 结构"""
        if isinstance(orig_place_pose, dict):
            return {
                'place_pose_stamped': sym_pose_stamped,
                'place_comp': orig_place_pose.get('place_comp', {'confidence': 1.0})
            }
        
        return {
            'place_pose_stamped': sym_pose_stamped,
            'place_comp': {'confidence': orig_place_pose.place_comp.confidence if hasattr(orig_place_pose, 'place_comp') else 1.0}
        }
    
    def merge_to_all(self) -> None:
        """
        将原始点和对称点交叉融合到 pTall (V3.5)
        
        与 GraspList.merge_to_all() 逻辑一致:
        - 按 pTi 的顺序
        - 将同一物体id的 Pose 与 pTSys 交叉插入
        - 最终排序: 11223344...
        """
        self.pTall.clear()
        
        for i, orig_item in enumerate(self.pTi):
            # 添加原始点
            self.pTall.append(orig_item)
            
            # 添加对应的对称点 (如果存在)
            if i < len(self.pTSys):
                self.pTall.append(self.pTSys[i])
    
    def generate_offset(self, h_offset: float) -> None:
        """
        为所有点生成 offset 版本 (V3.5 - 支持对称)
        
        对 pTi, pTSys 分别生成 offset 版本，然后融合到 pOall
        
        Args:
            h_offset: 偏移量 (米)
        """
        self.pOi.clear()
        self.pOSys.clear()
        self.pOall.clear()
        
        # 生成 pOi (原始点 offset)
        for orig_item in self.pTi:
            offset_item = self._create_offset_item(orig_item, h_offset)
            offset_item.source = "original"  # 保留原始变体标识
            self.pOi.append(offset_item)
        
        # 生成 pOSys (对称点 offset)
        for sym_item in self.pTSys:
            offset_item = self._create_offset_item(sym_item, h_offset)
            offset_item.source = "symmetric"  # 保留对称变体标识
            self.pOSys.append(offset_item)
        
        # 交叉融合到 pOall
        for i in range(max(len(self.pOi), len(self.pOSys))):
            if i < len(self.pOi):
                self.pOall.append(self.pOi[i])
            if i < len(self.pOSys):
                self.pOall.append(self.pOSys[i])
    
    def _create_offset_item(self, item: PlaceTargetItem, h_offset: float) -> PlaceTargetItem:
        """创建偏移后的 item"""
        offset_item = PlaceTargetItem()
        offset_item.header = item.header
        offset_item.object_info = item.object_info
        offset_item.confidence = item.confidence
        offset_item.associated_object_ids = item.associated_object_ids.copy()
        
        # 计算偏移后的 PoseStamped
        # 注意: 使用 -h_offset, offset 点沿接近方向反方向 (retreat)
        orig_pose_stamped = item.get_pose_stamped()
        offset_pose_stamped = offsetPose_stamped(orig_pose_stamped, -h_offset, "z")
        
        # 创建新的 place_pose
        if isinstance(item.place_pose, dict):
            offset_item.place_pose = {
                'place_pose_stamped': offset_pose_stamped,
                'place_comp': item.place_pose.get('place_comp', {'confidence': item.confidence})
            }
        else:
            offset_item.place_pose = {
                'place_pose_stamped': offset_pose_stamped,
                'place_comp': {'confidence': item.confidence}
            }
        
        return offset_item
    
    def get_count(self) -> int:
        """获取原始放置点数量"""
        return len(self.pTi)
    
    def get_all_count(self) -> int:
        """获取融合后点数量"""
        return len(self.pTall)


class TargetListManager:
    """
    抓取/放置目标列表总管理器
    
    整合 GraspList 和 PlaceList，提供统一接口
    """
    
    def __init__(self, h_offset: Optional[HOffset] = None):
        self.h_offset = h_offset or HOffset()
        self.glist = GraspList()
        self.plist = PlaceList()
    
    def clear_all(self) -> None:
        """清空所有列表"""
        self.glist.clear()
        self.plist.clear()
    
    def process_grasp_targets(self, grasp_targets: List[Any]) -> None:
        """
        处理抓取目标列表
        
        1. 按 confidence 降序排列
        2. 生成对称点
        3. 融合列表
        4. 生成 offset 版本
        
        Args:
            grasp_targets: GraspTarget[] 消息列表
        """
        self.glist.clear()
        
        # 添加所有目标
        for target in grasp_targets:
            if hasattr(target, 'grasp_pose'):
                # ROS 消息
                item = GraspTargetItem.from_ros_msg(target)
            else:
                # dict
                item = GraspTargetItem.from_dict(target)
            self.glist.add_original(item)
        
        # 按 confidence 排序
        self.glist.sort_by_confidence()
        
        # 生成对称点
        self.glist.generate_symmetric()
        
        # 融合列表
        self.glist.merge_to_all()
        
        # 生成 offset
        self.glist.generate_offset(self.h_offset.grasp)
    
    def process_place_targets(self, place_targets: List[Any]) -> None:
        """
        处理放置目标列表 (V3.5 - 支持对称变换)
        
        1. 保持原有顺序
        2. 生成对称点 (Z轴180°旋转)
        3. 融合列表 (交叉排列)
        4. 生成 offset 版本
        
        Args:
            place_targets: PlaceTarget[] 消息列表
        """
        self.plist.clear()
        
        # 添加所有目标 (保持顺序)
        for target in place_targets:
            if hasattr(target, 'place_pose'):
                # ROS 消息
                item = PlaceTargetItem.from_ros_msg(target)
            else:
                # dict
                item = PlaceTargetItem.from_dict(target)
            self.plist.add_target(item)
        
        # V3.5: 生成对称点
        self.plist.generate_symmetric()
        
        # V3.5: 融合列表
        self.plist.merge_to_all()
        
        # 生成 offset (V3.5: 现在也会处理对称点的 offset)
        self.plist.generate_offset(self.h_offset.place)
    
    def get_summary(self) -> Dict[str, int]:
        """获取列表统计"""
        return {
            "grasp_original": self.glist.get_count(),
            "grasp_symmetric": len(self.glist.gTSys),
            "grasp_all": self.glist.get_all_count(),
            "grasp_offset_all": len(self.glist.gOall),
            "place_original": self.plist.get_count(),
            "place_symmetric": len(self.plist.pTSys),
            "place_all": self.plist.get_all_count(),
            "place_offset_all": len(self.plist.pOall),
            # 向后兼容
            "place_target": self.plist.get_count(),
            "place_offset": len(self.plist.offset),
        }
