"""
g1_strategy.utils.point_assign
==============================

点分配工具模块 (Interface 层)

根据 Interface 文档 V1.2 定义:
- A.1 pointAssigned(): 核心函数，将 YOLO 抓取点与放置点配对

输入:
- yolo_grasp_pose[]: 来自 YOLO 节点的检测结果
- placeSpots.yaml: 放置点配置文件

输出:
- grasp_Target[]: 抓取目标列表 (按 confidence 降序)
- place_Target[]: 放置目标列表 (与 grasp_Target 一一对应)

注意: handlePTS() 和 assignedPTS() 属于 Task 层，不在本模块
"""

from typing import List, Tuple, Dict, Any, Optional
import yaml
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion
from std_msgs.msg import Header

# 消息类型 (需要编译 g1_interfaces 后导入)
# from g1_interfaces.msg import YoloGraspPose, GraspTarget, PlaceTarget, ObjectInfo


def load_place_spots(config_path: str) -> List[Dict[str, Any]]:
    """
    从 placeSpots.yaml 加载放置点配置
    
    placeSpots.yaml 格式应与 yolo_grasp_pose[] 格式类似:
    - name: string
    - type: string  
    - header: {frame_id: "torso_link", ...}
    - pose: {position: {x,y,z}, orientation: {x,y,z,w}}
    - confidence: float64
    
    注意：
    - Place 点只分配到 LEFT (Y > 0) 或 RIGHT (Y < 0) zone
    - Y = 0 的放置点不允许，会抛出 ValueError
    - SHARED zone 为预留功能，当前不启用
    
    Args:
        config_path: 配置文件路径
        
    Returns:
        放置点列表
        
    Raises:
        ValueError: 如果放置点 Y = 0
    """
    with open(config_path, 'r') as f:
        config = yaml.safe_load(f)
    
    place_spots = config.get('place_spots', [])
    
    # 转换为标准格式
    result = []
    for spot in place_spots:
        # 解析 header - 支持两种格式:
        # 1. header: {frame_id: "torso_link"}
        # 2. 顶层 frame_id: "torso_link"
        header_config = spot.get('header', {})
        if isinstance(header_config, dict):
            frame_id = header_config.get('frame_id', 'torso_link')
        else:
            frame_id = spot.get('frame_id', 'torso_link')
        
        # 检查 Y = 0（不允许）
        pose_config = spot.get('pose', {})
        position = pose_config.get('position', {})
        y_value = position.get('y', 0)
        
        if y_value == 0:
            spot_name = spot.get('name', 'unknown')
            raise ValueError(
                f"Place spot '{spot_name}' has Y=0 which is not allowed. "
                f"Place points must have Y > 0 (LEFT zone) or Y < 0 (RIGHT zone)."
            )
        
        entry = {
            'name': spot.get('name', ''),
            'type': spot.get('type', 'default'),  # 用于与 yolo class.type 匹配
            'header': {
                'frame_id': frame_id,
                'stamp': None
            },
            'pose': spot.get('pose', {}),
            'confidence': spot.get('confidence', 1.0)  # default 1.0
        }
        result.append(entry)
    
    return result


def pointAssigned(
    yolo_grasp_pose: List[Any],  # YoloGraspPose[] 或 Dict 列表
    place_spots_config: List[Dict[str, Any]]
) -> Tuple[List[Any], List[Any]]:
    """
    Interface 核心函数 A.1: pointAssigned()
    
    根据 Interface 文档 V1.2:
    1. 将抓取点信息按 confidence 降序输入 grasp_Target[]
    2. 遍历 yolo_grasp_pose[]，检查 class.type 是否与 placeSpots.yaml 匹配
    3. 匹配则生成对应的 place_Target
    
    Args:
        yolo_grasp_pose: YOLO 检测结果列表
            每个元素包含:
            - object_id: int
            - name: string (class.name)
            - type: string (class.type)
            - header: std_msgs/Header
            - pose_stamped: geometry_msgs/PoseStamped
            - confidence: float64
            
        place_spots_config: 从 placeSpots.yaml 加载的放置点配置
            每个元素包含:
            - object_id: int (has default value, will be specified according to the yolo_grasp_pose)
            - name: string
            - type: string (用于与 yolo class.type 匹配)
            - header: dict
            - pose: dict
            - confidence: float64
        
    Returns:
        (grasp_Target[], place_Target[]) 元组
        
        grasp_Target 结构:
        - header: std_msgs/Header
        - object_info: {object_id, name, type}
        - pose_stamped: geometry_msgs/PoseStamped
        - confidence: float64 (grasp_COMP)
        
        place_Target 结构:
        - header: std_msgs/Header  (来自 placeSpots.yaml)
        - object_info: {object_id, name, type} (与对应 grasp 一致)
        - pose_stamped: geometry_msgs/PoseStamped (来自 placeSpots.yaml)
        - confidence: float64 (place_COMP，如果没有就为1)
        
    Note:
        - grasp_Target[] 和 place_Target[] 的 size 应该相同
        - 多个 place_Target 可能只有 header、object_id、name 不同，其他相同（这是正常的）
    """
    # Step 1: 按 confidence 降序排列 yolo_grasp_pose
    sorted_yolo = sorted(
        yolo_grasp_pose, 
        key=lambda x: x.get('confidence', 0.0) if isinstance(x, dict) else getattr(x, 'confidence', 0.0),
        reverse=True
    )
    
    grasp_targets = []
    place_targets = []
    
    # Step 2: 遍历排序后的 yolo_grasp_pose
    for yolo_item in sorted_yolo:
        # 提取 yolo 信息
        if isinstance(yolo_item, dict):
            object_id = yolo_item.get('object_id', 0)
            class_name = yolo_item.get('name', '')
            class_type = yolo_item.get('type', '')
            yolo_header = yolo_item.get('header', {})
            yolo_pose = yolo_item.get('pose_stamped', yolo_item.get('pose', {}))
            yolo_confidence = yolo_item.get('confidence', 0.0)
        else:
            # ROS 消息对象
            object_id = yolo_item.object_id
            class_name = yolo_item.name
            class_type = yolo_item.type
            yolo_header = yolo_item.pose_stamped.header
            yolo_pose = yolo_item.pose_stamped
            yolo_confidence = yolo_item.confidence
        
        # 创建 grasp_Target
        grasp_target = {
            'header': yolo_header,
            'object_info': {
                'object_id': object_id,
                'name': class_name,
                'type': class_type
            },
            'pose_stamped': yolo_pose,
            'confidence': yolo_confidence  # grasp_COMP
        }
        grasp_targets.append(grasp_target)
        
        # Step 3: 检查 class.type 是否与 placeSpots.yaml 匹配
        matched_place = None
        for place_spot in place_spots_config:
            place_type = place_spot.get('type', 'default')
            # 如果 type 匹配，或者 place_spot 是 default 类型
            if place_type == class_type or place_type == 'default':
                matched_place = place_spot
                break
        
        # 如果没有匹配，使用第一个可用的 place_spot
        if matched_place is None and len(place_spots_config) > 0:
            matched_place = place_spots_config[0]
        
        # 创建 place_Target
        if matched_place:
            # place_COMP: confidence，文档说 "如果没有就为空"，但实际使用时需要默认值 1.0
            place_confidence = matched_place.get('confidence')
            if place_confidence is None:
                place_confidence = 1.0  # 默认置信度
            
            place_target = {
                'header': matched_place.get('header', {'frame_id': 'torso_link'}),
                'object_info': {
                    'object_id': object_id,  # 与 grasp 一致
                    'name': class_name,       # 与 grasp 一致
                    'type': class_type        # 与 grasp 一致
                },
                'pose_stamped': matched_place.get('pose', {}),  # 统一使用 pose_stamped 键名
                'confidence': place_confidence  # place_COMP
            }
        else:
            # 没有可用的放置点
            place_target = {
                'header': {'frame_id': 'torso_link'},
                'object_info': {
                    'object_id': object_id,
                    'name': class_name,
                    'type': class_type
                },
                'pose_stamped': {},  # 统一使用 pose_stamped 键名
                'confidence': 1.0    # 默认置信度
            }
        
        place_targets.append(place_target)
    
    return grasp_targets, place_targets
