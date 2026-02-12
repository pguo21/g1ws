"""
g1_strategy_interface.py
========================

高层-智能决策层 Interface 节点

根据 Interface 文档 V1.2 定义

功能:
1. 订阅 YOLO Topic: \\yolo_grasp_pose
2. 管理 CLI 交互 (set_mode)
3. 调用 pointAssigned() 生成 grasp_Target[] / place_Target[]
4. 维护 scene_id
5. 作为 Action Client 调用 \\StrategyTaskAction

接口:
- Topic Sub: \\yolo_grasp_pose (YoloGraspPose[] 输入)
- Action Client: \\StrategyTaskAction_Client_ (Interface -> Task)

配置文件:
- placeSpots.yaml: 放置点定义

数据约束:
- pose_stamped.header.frame_id 必须为 torso_link
- 同一批次输出内 scene_id 必须一致
- object_id 在同一 scene_id 内必须稳定
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from rclpy.callback_groups import ReentrantCallbackGroup
from ament_index_python.packages import get_package_share_directory

import os
import threading
import hashlib
from typing import List, Optional, Any, Dict

from std_msgs.msg import Header, Bool
from geometry_msgs.msg import PoseStamped, Pose, Point, Quaternion

# g1_interfaces 消息 (编译后导入)
from g1_interfaces.msg import (
    GraspTarget, PlaceTarget,
    ObjectInfo, ObjectClass,
    GraspPose, PlacePose,
    GraspCOMP, PlaceCOMP
)
# YOLO 消息使用 active_vision_interfaces (与 grasp_pose_publisher 保持一致)
from active_vision_interfaces.msg import (
    YoloGraspPose,
    YoloGraspPoseArray,
)
from g1_interfaces.action import StrategyTask

# 本地 utils
from g1_strategy.utils.point_assign import pointAssigned, load_place_spots
from g1_strategy.utils.set_mode import set_mode, OperationMode, TaskType, ArmNum, InterfaceContext
from g1_strategy.utils.scene_id import get_scene_id_manager


class G1StrategyInterface(Node):
    """
    G1 Strategy Interface Node
    
    高层智能决策层，负责:
    1. 接收 YOLO 检测结果
    2. CLI 交互管理
    3. 生成并发送 InterfaceOutput 给 Task
    """
    
    def __init__(self) -> None:
        super().__init__("g1_strategy_interface")
        
        # ============================================================
        # 参数声明
        # ============================================================
        self.declare_parameter('place_spots_config', 'config/placeSpots.yaml')
        self.declare_parameter('grasp_spots_config', 'config/graspSpots_test.yaml')
        
        # ============================================================
        # 加载配置
        # ============================================================
        # 1. 加载放置点配置 (placeSpots.yaml)
        config_path = self.get_parameter('place_spots_config').get_parameter_value().string_value
        
        # 尝试从 package share 目录加载
        try:
            package_share = get_package_share_directory('g1_strategy')
            full_config_path = os.path.join(package_share, config_path)
            if os.path.exists(full_config_path):
                config_path = full_config_path
        except Exception:
            pass
        
        self._place_spots_config: List[Any] = []
        if os.path.exists(config_path):
            self._place_spots_config = load_place_spots(config_path)
            # 统计每种类型的放置点数量
            spot_types = {}
            for spot in self._place_spots_config:
                spot_type = spot.get('type', 'unknown')
                spot_types[spot_type] = spot_types.get(spot_type, 0) + 1
            
            type_info = ', '.join([f"{t}={c}" for t, c in spot_types.items()])
            self.get_logger().info(f"Loaded {len(self._place_spots_config)} place spot(s) from {config_path}")
            self.get_logger().info(f"  Place spot types: {type_info}")
        else:
            self.get_logger().warn(f"Place spots config not found: {config_path}")
        
        # 2. 加载抓取点配置 (graspSpots_test.yaml) - MANUAL 模式使用
        grasp_config_path = self.get_parameter('grasp_spots_config').get_parameter_value().string_value
        try:
            package_share = get_package_share_directory('g1_strategy')
            full_grasp_config_path = os.path.join(package_share, grasp_config_path)
            if os.path.exists(full_grasp_config_path):
                grasp_config_path = full_grasp_config_path
        except Exception:
            pass
        
        self._grasp_spots_config: List[Any] = []
        if os.path.exists(grasp_config_path):
            self._grasp_spots_config = self._load_grasp_spots(grasp_config_path)
            self.get_logger().info(f"Loaded {len(self._grasp_spots_config)} grasp spot(s) from {grasp_config_path}")
        else:
            self.get_logger().warn(f"Grasp spots config not found: {grasp_config_path}")
        
        # ============================================================
        # 状态变量
        # ============================================================
        self._scene_id_manager = get_scene_id_manager()
        self._yolo_grasp_pose: List[Any] = []  # 缓存 YOLO 检测结果
        self._yolo_lock = threading.Lock()
        self._yolo_data_hash: Optional[str] = None  # 当前 YOLO 数据的哈希值
        self._last_executed_hash: Optional[str] = None  # 上次执行的数据哈希
        self._yolo_collecting: bool = True  # YOLO 数据收集状态 (默认开启)
        
        self._current_mode: OperationMode = OperationMode.MANUAL
        self._current_arm_num: ArmNum = ArmNum.ONE
        self._current_task_type: TaskType = TaskType.GRASP_PLACE
        
        # 缓存上次执行的参数，用于重复执行
        self._last_execution_params: Optional[Dict[str, str]] = None
        self._is_first_execution: bool = True  # 标记是否是首次执行
        self._task_completed: bool = False  # 标记任务是否完成
        
        # ============================================================
        # ROS 接口
        # ============================================================
        self._callback_group = ReentrantCallbackGroup()
        
        # Topic Subscriber: /yolo_grasp_poses (YoloGraspPoseArray)
        self._yolo_sub = self.create_subscription(
            YoloGraspPoseArray,
            '/yolo_grasp_poses',
            self._yolo_callback,
            10,
            callback_group=self._callback_group
        )
        
        # Topic Publisher: /yolo/trigger (Bool) - 触发 YOLO 检测
        self._yolo_trigger_pub = self.create_publisher(
            Bool,
            '/yolo/trigger',
            10
        )
        
        # Action Client: \StrategyTaskAction_Client_
        self._strategy_task_client = ActionClient(
            self,
            StrategyTask,
            '/strategy_task_action',
            callback_group=self._callback_group
        )
        
        # ============================================================
        # 创建 InterfaceContext 供 set_mode() 使用
        # ============================================================
        self._interface_context = InterfaceContext(
            get_yolo_data=self._get_yolo_data,
            get_place_spots_config=self._get_place_spots_config,
            get_grasp_spots_config=self._get_grasp_spots_config,
            scene_id_manager=self._scene_id_manager,
            action_client_callback=self._send_strategy_task_goal,
            start_yolo_collection=self.start_yolo_collection,
            stop_yolo_collection=self.stop_yolo_collection,
            trigger_yolo_detection=self.trigger_yolo_detection,
            logger=self.get_logger()
        )
        
        self.get_logger().info("g1_strategy_interface initialized")
    
    # ============================================================
    # 配置加载方法
    # ============================================================
    
    def _load_grasp_spots(self, config_path: str) -> List[Any]:
        """
        加载抓取点配置文件 (graspSpots_test.yaml)
        
        Args:
            config_path: YAML 配置文件路径
            
        Returns:
            抓取点列表，格式与 YOLO 数据一致
        """
        import yaml
        
        grasp_spots = []
        try:
            with open(config_path, 'r') as f:
                config = yaml.safe_load(f)
            
            spots = config.get('grasp_spots', [])
            for i, spot in enumerate(spots):
                # 转换为与 YOLO 数据相同的内部格式
                pose_stamped = PoseStamped()
                pose_stamped.header.frame_id = spot.get('header', {}).get('frame_id', 'torso_link')
                
                pose_data = spot.get('pose', {})
                pos = pose_data.get('position', {})
                ori = pose_data.get('orientation', {})
                
                pose_stamped.pose.position.x = float(pos.get('x', 0.0))
                pose_stamped.pose.position.y = float(pos.get('y', 0.0))
                pose_stamped.pose.position.z = float(pos.get('z', 0.0))
                pose_stamped.pose.orientation.x = float(ori.get('x', 0.0))
                pose_stamped.pose.orientation.y = float(ori.get('y', 0.0))
                pose_stamped.pose.orientation.z = float(ori.get('z', 0.0))
                pose_stamped.pose.orientation.w = float(ori.get('w', 1.0))
                
                grasp_item = {
                    'object_id': i + 1,  # 从 1 开始分配 ID
                    'name': spot.get('name', f'object_{i}'),
                    'type': spot.get('type', 'unknown'),
                    'header': {
                        'stamp': None,
                        'frame_id': pose_stamped.header.frame_id
                    },
                    'pose_stamped': pose_stamped,
                    'confidence': float(spot.get('confidence', 1.0))
                }
                grasp_spots.append(grasp_item)
                
        except Exception as e:
            self.get_logger().error(f"Failed to load grasp spots: {e}")
        
        return grasp_spots
    
    # ============================================================
    # Context 数据访问方法
    # ============================================================
    
    def _get_yolo_data(self) -> List[Any]:
        """获取当前 YOLO 缓存数据"""
        with self._yolo_lock:
            return self._yolo_grasp_pose.copy()
    
    def _get_place_spots_config(self) -> List[Any]:
        """获取放置点配置"""
        return self._place_spots_config
    
    def _get_grasp_spots_config(self) -> List[Any]:
        """获取抓取点配置 (MANUAL 模式使用)"""
        return self._grasp_spots_config
    
    def _compute_yolo_data_hash(self) -> str:
        """
        计算当前 YOLO 数据的哈希值
        用于判断数据是否是新的一批
        """
        # 提取关键信息：object_id, name, type, position
        data_key = []
        for item in self._yolo_grasp_pose:
            pos = item['pose_stamped'].pose.position
            data_key.append(f"{item['object_id']}_{item['name']}_{item['type']}_"
                          f"{pos.x:.3f}_{pos.y:.3f}_{pos.z:.3f}")
        
        # 排序后生成哈希（确保顺序一致）
        data_str = '|'.join(sorted(data_key))
        return hashlib.md5(data_str.encode()).hexdigest()
    
    def _is_yolo_data_new(self) -> bool:
        """检查当前 YOLO 数据是否是新的"""
        if self._yolo_data_hash is None or self._last_executed_hash is None:
            return True
        return self._yolo_data_hash != self._last_executed_hash
    
    # ============================================================
    # YOLO Topic 回调
    # ============================================================
    
    def _yolo_callback(self, msg: YoloGraspPoseArray) -> None:
        """
        接收 YOLO 检测结果 (数组消息)
        
        消息格式 (YoloGraspPoseArray):
        - header: std_msgs/Header
        - detections: YoloGraspPose[]
        
        YoloGraspPose:
        - int32 object_id
        - string object_name    # 物体名称
        - string object_type    # "ring" / "nonring" / "unknown"
        - header: std_msgs/Header
        - geometry_msgs/Pose pose
        - float64 confidence
        
        注意：
        - 每次收到数组消息时，完全替换缓存（而非追加）
        - 数据收集由 _yolo_collecting 状态控制
        """
        with self._yolo_lock:
            # 如果不在收集状态，忽略消息
            if not self._yolo_collecting:
                return
            
            # 清空旧数据，用新的检测结果完全替换
            self._yolo_grasp_pose.clear()
            
            # 遍历数组中的每个检测结果
            for detection in msg.detections:
                # 将 active_vision_pkg 的 Pose 转换为 PoseStamped
                pose_stamped = PoseStamped()
                pose_stamped.header = detection.header if detection.header.frame_id else msg.header
                pose_stamped.pose = detection.pose
                
                # 将 ROS 消息转换为内部格式
                yolo_item = {
                    'object_id': detection.object_id,
                    'name': detection.object_name,  # active_vision 用 object_name
                    'type': detection.object_type,  # active_vision 用 object_type
                    'header': {
                        'stamp': pose_stamped.header.stamp,
                        'frame_id': pose_stamped.header.frame_id
                    },
                    'pose_stamped': pose_stamped,
                    'confidence': detection.confidence
                }
                
                self._yolo_grasp_pose.append(yolo_item)
            
            # 更新数据哈希值（用于判断数据是否改变）
            if self._yolo_grasp_pose:
                self._yolo_data_hash = self._compute_yolo_data_hash()
            
        if msg.detections:
            self.get_logger().info(f"[YOLO] Received {len(msg.detections)} detections, "
                                   f"buffer_size={len(self._yolo_grasp_pose)}")
    
    def clear_yolo_buffer(self) -> None:
        """
        清空 YOLO 数据缓存
        
        在以下情况调用：
        1. 用户确认要继续执行新任务时
        2. 开始新一轮数据收集前
        """
        with self._yolo_lock:
            old_count = len(self._yolo_grasp_pose)
            self._yolo_grasp_pose.clear()
            self._yolo_data_hash = None
            self.get_logger().info(f"[YOLO] Buffer cleared ({old_count} items removed)")
    
    def start_yolo_collection(self) -> None:
        """开始收集 YOLO 数据"""
        with self._yolo_lock:
            self._yolo_collecting = True
            self.get_logger().info("[YOLO] Data collection started")
    
    def stop_yolo_collection(self) -> None:
        """停止收集 YOLO 数据"""
        with self._yolo_lock:
            self._yolo_collecting = False
            self.get_logger().info(f"[YOLO] Data collection stopped, buffer_size={len(self._yolo_grasp_pose)}")
    
    def trigger_yolo_detection(self) -> None:
        """
        触发 YOLO 节点进行一次检测
        
        发布 Bool(True) 到 /yolo/trigger topic
        YOLO 节点 (grasp_pose_publisher.py) 会在收到 trigger 后启动检测
        """
        trigger_msg = Bool()
        trigger_msg.data = True
        self._yolo_trigger_pub.publish(trigger_msg)
        self.get_logger().info("[YOLO] Trigger sent to /yolo/trigger")
    
    # ============================================================
    # CLI 交互: set_mode 模块 B.1
    # ============================================================
    
    def handle_set_mode(self, mode: str) -> str:
        """
        处理模式设置入口
        
        根据 Interface 文档 B.1:
        直接调用 set_mode(mode, context)，所有交互在 set_mode 内部完成:
        1. 询问 armNUM (CLI 输入)
        2. 询问 task_Type (CLI 输入)
        3. [MANUAL] 询问抓取点 (CLI 输入)
        4. 调用 pointAssigned()
        5. 递增 scene_id
        6. 调用 StrategyTaskAction
        
        Args:
            mode: "AUTO" 或 "MANUAL"
            
        Returns:
            执行结果字符串 "Task Completed" 或错误信息
        """
        self._current_mode = OperationMode.AUTO if mode.upper() == "AUTO" else OperationMode.MANUAL
        
        # 调用 set_mode，所有交互在 set_mode 内部完成
        result = set_mode(mode=mode, context=self._interface_context)
        
        # 缓存执行参数
        self._last_execution_params = {
            'mode': mode,
            'arm_num': self._interface_context.arm_num,
            'task_type': self._interface_context.task_type
        }
        
        # 标记已执行过，下次任务完成后需要询问
        self._is_first_execution = False
        
        # 记录已执行的数据哈希
        with self._yolo_lock:
            self._last_executed_hash = self._yolo_data_hash
        
        return result
    
    # ============================================================
    # Action Client: StrategyTaskAction
    # ============================================================
    
    def _send_strategy_task_goal(self, goal_dict: dict) -> Any:
        """
        发送 StrategyTask Action Goal
        
        Goal 结构:
        - header: std_msgs/Header
        - scene_id: int32
        - task_type: string
        - arm_num: string
        - grasp_targets: GraspTarget[]
        - place_targets: PlaceTarget[]
        
        Args:
            goal_dict: Goal 数据字典
            
        Returns:
            Action Result
        """
        self.get_logger().info(f"Sending StrategyTask Goal: scene_id={goal_dict['scene_id']}, "
                               f"task_type={goal_dict['task_type']}, arm_num={goal_dict['arm_num']}")
        self.get_logger().info(f"  grasp_targets: {len(goal_dict['grasp_targets'])}")
        self.get_logger().info(f"  place_targets: {len(goal_dict['place_targets'])}")
        
        # 构建 Action Goal 消息
        goal_msg = StrategyTask.Goal()
        goal_msg.header = Header()
        goal_msg.header.stamp = self.get_clock().now().to_msg()
        goal_msg.header.frame_id = 'torso_link'
        goal_msg.scene_id = goal_dict['scene_id']
        goal_msg.task_type = goal_dict['task_type']
        goal_msg.arm_num = goal_dict['arm_num']
        goal_msg.grasp_targets = self._convert_to_grasp_targets(goal_dict['grasp_targets'])
        goal_msg.place_targets = self._convert_to_place_targets(goal_dict['place_targets'])
        
        # 等待 Action Server
        if not self._strategy_task_client.wait_for_server(timeout_sec=5.0):
            self.get_logger().error("StrategyTask Action Server not available")
            return {'status': 'SERVER_NOT_AVAILABLE', 'scene_id': goal_dict['scene_id']}
        
        # 发送 Goal
        send_goal_future = self._strategy_task_client.send_goal_async(
            goal_msg,
            feedback_callback=self._strategy_task_feedback_callback
        )
        send_goal_future.add_done_callback(self._strategy_task_goal_response_callback)
        
        return {'status': 'SENT', 'scene_id': goal_dict['scene_id']}
    
    def _convert_to_grasp_targets(self, targets: List[dict]) -> List[GraspTarget]:
        """
        将 dict 列表转换为 GraspTarget[] 消息
        
        GraspTarget 结构:
        - header: std_msgs/Header
        - object_INFO: ObjectInfo<object_id, class<name, type>>
        - grasp_pose: GraspPose<graspPose_stamped, grasp_COMP>
        """
        grasp_msgs = []
        for t in targets:
            msg = GraspTarget()
            
            # header
            msg.header = Header()
            header_dict = t.get('header', {})
            msg.header.frame_id = header_dict.get('frame_id', 'torso_link')
            msg.header.stamp = self.get_clock().now().to_msg()
            
            # object_INFO<object_id, class<name, type>>
            msg.object_info = ObjectInfo()
            obj_info = t.get('object_info', {})
            msg.object_info.object_id = obj_info.get('object_id', 0)
            msg.object_info.object_class = ObjectClass()  # class 是 Python 关键字，ROS 用 class_
            msg.object_info.object_class.name = obj_info.get('name', '')
            msg.object_info.object_class.type = obj_info.get('type', '')
            
            # grasp_pose<graspPose_stamped, grasp_COMP>
            msg.grasp_pose = GraspPose()
            msg.grasp_pose.grasp_pose_stamped = self._dict_to_pose_stamped(
                header_dict,
                t.get('pose_stamped', {})
            )
            msg.grasp_pose.grasp_comp = GraspCOMP()
            msg.grasp_pose.grasp_comp.confidence = t.get('confidence', 0.0)
            
            grasp_msgs.append(msg)
        
        return grasp_msgs
    
    def _convert_to_place_targets(self, targets: List[dict]) -> List[PlaceTarget]:
        """
        将 dict 列表转换为 PlaceTarget[] 消息
        
        PlaceTarget 结构:
        - header: std_msgs/Header
        - object_INFO: ObjectInfo<object_id, class<name, type>>
        - place_pose: PlacePose<placePose_stamped, place_COMP>
        """
        place_msgs = []
        for t in targets:
            msg = PlaceTarget()
            
            # header
            msg.header = Header()
            header_dict = t.get('header', {})
            msg.header.frame_id = header_dict.get('frame_id', 'torso_link')
            msg.header.stamp = self.get_clock().now().to_msg()
            
            # object_INFO<object_id, class<name, type>>
            msg.object_info = ObjectInfo()
            obj_info = t.get('object_info', {})
            msg.object_info.object_id = obj_info.get('object_id', 0)
            msg.object_info.object_class = ObjectClass()
            msg.object_info.object_class.name = obj_info.get('name', '')
            msg.object_info.object_class.type = obj_info.get('type', '')
            
            # place_pose<placePose_stamped, place_COMP>
            msg.place_pose = PlacePose()
            msg.place_pose.place_pose_stamped = self._dict_to_pose_stamped(
                header_dict,
                t.get('pose_stamped', {})
            )
            msg.place_pose.place_comp = PlaceCOMP()
            # place_COMP.confidence 可选，无则为 0
            conf = t.get('confidence')
            msg.place_pose.place_comp.confidence = conf if conf is not None else 0.0
            
            place_msgs.append(msg)
        
        return place_msgs
    
    def _dict_to_pose_stamped(self, header_dict: dict, pose_data: Any) -> PoseStamped:
        """
        将 dict 格式转换为 PoseStamped 消息
        
        Args:
            header_dict: header 信息字典 {frame_id, stamp}
            pose_data: 位姿数据，可以是 PoseStamped、Pose 或 dict
            
        Returns:
            PoseStamped 消息
        """
        # 如果 pose_data 已经是 PoseStamped，更新时间戳后返回
        if isinstance(pose_data, PoseStamped):
            # 更新时间戳为当前时间
            pose_data.header.stamp = self.get_clock().now().to_msg()
            return pose_data
        
        pose_stamped = PoseStamped()
        
        # Header
        pose_stamped.header.frame_id = header_dict.get('frame_id', 'torso_link')
        pose_stamped.header.stamp = self.get_clock().now().to_msg()
        
        # 如果 pose_data 是 Pose，直接使用
        if isinstance(pose_data, Pose):
            pose_stamped.pose = pose_data
            return pose_stamped
        elif isinstance(pose_data, dict):
            # 从 dict 解析
            position = pose_data.get('position', {})
            orientation = pose_data.get('orientation', {})
            
            pose_stamped.pose.position.x = float(position.get('x', 0.0))
            pose_stamped.pose.position.y = float(position.get('y', 0.0))
            pose_stamped.pose.position.z = float(position.get('z', 0.0))
            
            pose_stamped.pose.orientation.x = float(orientation.get('x', 0.0))
            pose_stamped.pose.orientation.y = float(orientation.get('y', 0.0))
            pose_stamped.pose.orientation.z = float(orientation.get('z', 0.0))
            pose_stamped.pose.orientation.w = float(orientation.get('w', 1.0))
        
        return pose_stamped
    
    def _strategy_task_feedback_callback(self, feedback_msg: Any) -> None:
        """
        处理 StrategyTask Feedback
        
        根据文档，Feedback 结构:
        - header
        - action_INFO (scene_id, stage_id, op_id)
        - action_COMP (type, stage, arm)
        - task_Module
        - task_Status
        
        需要完整输出所有字段
        """
        feedback = feedback_msg.feedback
        
        # 输出 header
        self.get_logger().info(f"=== StrategyTask Feedback ===")
        self.get_logger().info(f"  header.frame_id: {feedback.header.frame_id}")
        
        # 输出 action_INFO
        self.get_logger().info(f"  action_INFO:")
        self.get_logger().info(f"    scene_id: {feedback.action_info.scene_id}")
        self.get_logger().info(f"    stage_id: {feedback.action_info.stage_id}")
        self.get_logger().info(f"    op_id: {feedback.action_info.op_id}")
        
        # 输出 action_COMP
        self.get_logger().info(f"  action_COMP:")
        self.get_logger().info(f"    type: {feedback.action_comp.type}")
        self.get_logger().info(f"    stage: {feedback.action_comp.stage}")
        self.get_logger().info(f"    arm: {feedback.action_comp.arm}")
        
        # 输出 task_Module
        self.get_logger().info(f"  task_Module: {feedback.task_module}")
        
        # 输出 task_Status
        self.get_logger().info(f"  task_Status:")
        if hasattr(feedback.task_status, 'process_time'):
            self.get_logger().info(f"    process_time: {feedback.task_status.process_time}")
        if hasattr(feedback.task_status, 'object_completed'):
            self.get_logger().info(f"    object_completed: {feedback.task_status.object_completed}")
        if hasattr(feedback.task_status, 'objects_total'):
            self.get_logger().info(f"    objects_total: {feedback.task_status.objects_total}")
        if hasattr(feedback.task_status, 'status_msg'):
            self.get_logger().info(f"    status_msg: {feedback.task_status.status_msg}")
    
    def _strategy_task_goal_response_callback(self, future: Any) -> None:
        """
        处理 Goal 响应
        """
        goal_handle = future.result()
        if not goal_handle.accepted:
            self.get_logger().warn("StrategyTask Goal rejected")
            return
        
        self.get_logger().info("StrategyTask Goal accepted")
        result_future = goal_handle.get_result_async()
        result_future.add_done_callback(self._strategy_task_result_callback)
    
    def _strategy_task_result_callback(self, future: Any) -> None:
        """
        处理 StrategyTask Result
        
        根据文档，Result 结构 (同 Feedback):
        - header
        - action_INFO (scene_id, stage_id, op_id)
        - action_COMP (type, stage, arm)
        - task_Module
        - task_Status
        
        文档说: "输出 RESULT"
        """
        result = future.result().result
        
        # 输出 header
        self.get_logger().info(f"=== StrategyTask Result ===")
        self.get_logger().info(f"  header.frame_id: {result.header.frame_id}")
        
        # 输出 action_INFO
        self.get_logger().info(f"  action_INFO:")
        self.get_logger().info(f"    scene_id: {result.action_info.scene_id}")
        self.get_logger().info(f"    stage_id: {result.action_info.stage_id}")
        self.get_logger().info(f"    op_id: {result.action_info.op_id}")
        
        # 输出 action_COMP
        self.get_logger().info(f"  action_COMP:")
        self.get_logger().info(f"    type: {result.action_comp.type}")
        self.get_logger().info(f"    stage: {result.action_comp.stage}")
        self.get_logger().info(f"    arm: {result.action_comp.arm}")
        
        # 输出 task_Module
        self.get_logger().info(f"  task_Module: {result.task_module}")
        
        # 输出 task_Status
        self.get_logger().info(f"  task_Status:")
        if hasattr(result.task_status, 'process_time'):
            self.get_logger().info(f"    process_time: {result.task_status.process_time}")
        if hasattr(result.task_status, 'object_completed'):
            self.get_logger().info(f"    object_completed: {result.task_status.object_completed}")
        if hasattr(result.task_status, 'objects_total'):
            self.get_logger().info(f"    objects_total: {result.task_status.objects_total}")
        if hasattr(result.task_status, 'status_msg'):
            self.get_logger().info(f"    status_msg: {result.task_status.status_msg}")
        
        # 标记任务完成，主循环会检测并处理后续交互
        self._task_completed = True
        self.get_logger().info("")
        self.get_logger().info("=" * 70)
        self.get_logger().info("Task completed!")
    
    def _execute_with_cached_params(self) -> bool:
        """
        使用缓存的参数直接执行任务（跳过输入环节）
        
        Returns:
            bool: True 表示成功发送任务, False 表示需要重新输入参数
        """
        from g1_strategy.utils.point_assign import pointAssigned
        from g1_strategy.utils.set_mode import _build_strategy_task_goal
        
        mode = self._last_execution_params['mode']
        arm_num = self._last_execution_params['arm_num']
        task_type = self._last_execution_params['task_type']
        
        if mode.upper() == "AUTO":
            # AUTO 模式：使用 YOLO 数据
            self.get_logger().info("AUTO Mode INFO: Start to assign points")
            yolo_data = self._interface_context.get_yolo_data()
            place_spots_config = self._interface_context.get_place_spots_config()
            grasp_targets, place_targets = pointAssigned(yolo_data, place_spots_config)
            
            if len(grasp_targets) == 0:
                self.get_logger().error("AUTO Mode ERROR: No grasp targets from YOLO data.")
                return False
            
            # 递增 scene_id
            scene_id = self._scene_id_manager.update_scene_id(force_increment=True)
            
            # 记录已执行的数据哈希
            with self._yolo_lock:
                self._last_executed_hash = self._yolo_data_hash
            
            # 构建 Goal 并发送
            goal = _build_strategy_task_goal(
                scene_id=scene_id,
                task_type=task_type,
                arm_num=arm_num,
                grasp_targets=grasp_targets,
                place_targets=place_targets
            )
            
            self.get_logger().info("AUTO Mode INFO: Start to execute task")
            self._send_strategy_task_goal(goal)
            return True
        
        else:
            # MANUAL 模式需要重新输入，不支持缓存
            self.get_logger().warn("MANUAL mode doesn't support cached execution.")
            return False

    # ============================================================
    # 辅助方法
    # ============================================================
    
    def clear_yolo_cache(self) -> None:
        """清空 YOLO 缓存"""
        with self._yolo_lock:
            self._yolo_grasp_pose.clear()
        self.get_logger().info("YOLO cache cleared")
    
    def get_current_scene_id(self) -> int:
        """获取当前 scene_id"""
        return self._scene_id_manager.scene_id
    
    def update_scene_id(self) -> int:
        """
        递增 scene_id
        
        根据文档约束:
        当"物体集合/物体位姿/放置点定义"发生变化时递增
        """
        return self._scene_id_manager.update_scene_id(force_increment=True)
    
    def has_yolo_data(self) -> bool:
        """检查是否有 YOLO 数据"""
        with self._yolo_lock:
            return len(self._yolo_grasp_pose) > 0


def _wait_for_yolo_data(node, clear_first: bool = False) -> bool:
    """
    等待 YOLO 数据
    
    流程:
    1. 如果 clear_first=True，先清空缓存再开始收集
    2. 发送 trigger 到 YOLO 节点启动检测
    3. 等待数据到达（用户可以 N 取消，T 重新触发）
    4. 数据到达后返回 True
    
    Args:
        node: G1StrategyInterface 节点
        clear_first: 是否先清空缓存（用于新任务开始时）
    
    Returns:
        bool: True 表示有数据可用, False 表示用户取消
    """
    import select
    import sys
    import time
    
    # 如果需要先清空缓存
    if clear_first:
        node.clear_yolo_buffer()
        node.start_yolo_collection()
        # 发送 trigger 启动 YOLO 检测
        node.trigger_yolo_detection()
        node.get_logger().info("Waiting for NEW YOLO data... (N=cancel, T=re-trigger)")
    else:
        # 首次运行，检查是否已有数据
        if node.has_yolo_data():
            node.get_logger().info(f"YOLO data available: {len(node._yolo_grasp_pose)} items")
            return True
        # 没有数据，启动收集并触发检测
        node.start_yolo_collection()
        node.trigger_yolo_detection()
        node.get_logger().info("Waiting for YOLO data... (N=cancel, T=re-trigger)")
    
    # 等待新数据或用户取消
    while rclpy.ok():
        # 检查是否有用户输入（非阻塞，超时 0.5 秒）
        if select.select([sys.stdin], [], [], 0.5)[0]:
            user_input = sys.stdin.readline().strip().upper()
            if user_input == 'N':
                node.get_logger().info("Cancelled waiting for YOLO data.")
                return False
            elif user_input == 'T':
                # 重新触发 YOLO 检测
                node.clear_yolo_buffer()
                node.trigger_yolo_detection()
                node.get_logger().info("Re-triggered YOLO detection... (N=cancel, T=re-trigger)")
                continue
        
        # 检查是否有数据
        if node.has_yolo_data():
            with node._yolo_lock:
                count = len(node._yolo_grasp_pose)
            node.get_logger().info(f"YOLO data received: {count} items")
            return True
    
    return False


def main(args=None) -> None:
    rclpy.init(args=args)
    node = G1StrategyInterface()
    
    # 创建独立线程运行 ROS2 spin
    import threading
    import time
    spin_thread = threading.Thread(target=lambda: rclpy.spin(node), daemon=True)
    spin_thread.start()
    
    try:
        # ============================================================
        # 主循环：处理所有用户输入
        # ============================================================
        is_first_run = True
        
        while rclpy.ok():
            # 重置任务完成标志
            node._task_completed = False
            
            if is_first_run:
                # ========== 首次执行流程 ==========
                # Step 1: 询问 mode
                node.get_logger().info("Mode INFO: Please enter your mode (AUTO/MANUAL):")
                mode_input = input().strip().upper()
                
                if mode_input not in ['AUTO', 'MANUAL']:
                    node.get_logger().error(f"Invalid mode '{mode_input}'. Please use AUTO or MANUAL.")
                    continue
                
                # Step 2: 等待 YOLO 数据（AUTO 模式需要）
                # 首次运行不清空缓存，使用已有数据
                if mode_input == 'AUTO':
                    if not _wait_for_yolo_data(node, clear_first=False):
                        # 用户取消，重新询问 mode
                        continue
                
                # Step 3: 停止收集，执行任务
                node.stop_yolo_collection()
                result = node.handle_set_mode(mode_input)
                node.get_logger().info(f"Mode execution result: {result}")
                
                # 检查是否执行成功（有错误则重新开始）
                if "ERROR" in result:
                    node.start_yolo_collection()  # 重新开始收集
                    continue
                
                is_first_run = False
                
            else:
                # ========== 后续执行流程（任务完成后） ==========
                # Step 4: 任务完成，询问是否继续
                node.get_logger().info("Do you want to continue? (Y/N):")
                continue_input = input().strip().upper()
                
                if continue_input != 'Y':
                    node.get_logger().info("Terminating node...")
                    break
                
                # Step 5: 用户确认继续，立即清空旧数据并等待新 YOLO 数据
                # clear_first=True 会先清空缓存再开始收集
                if not _wait_for_yolo_data(node, clear_first=True):
                    # 用户取消，返回到 "Do you want to continue?" 询问
                    continue
                
                # Step 6: 询问是否使用相同参数
                node.get_logger().info("Use same parameters? (Y/N):")
                same_params_input = input().strip().upper()
                
                # 停止收集，开始执行
                node.stop_yolo_collection()
                
                if same_params_input == 'Y' and node._last_execution_params:
                    # 使用缓存参数
                    mode = node._last_execution_params['mode']
                    node.get_logger().info(f"Re-executing with cached parameters: "
                                         f"mode={mode}, "
                                         f"arm_num={node._last_execution_params['arm_num']}, "
                                         f"task_type={node._last_execution_params['task_type']}")
                    
                    # 执行缓存参数
                    success = node._execute_with_cached_params()
                    if not success:
                        # MANUAL 模式不支持缓存，需要重新输入
                        node.get_logger().info("Please re-enter parameters.")
                        node.start_yolo_collection()
                        is_first_run = True  # 重新进入首次执行流程
                        continue
                else:
                    # 用户选择重新输入参数，清空缓存
                    node._last_execution_params = None
                    node.get_logger().info("Parameters cleared. Please enter new parameters.")
                    node.start_yolo_collection()
                    is_first_run = True  # 重新进入首次执行流程
                    continue
            
            # ========== 等待任务完成 ==========
            # Result 回调会设置 _task_completed = True
            while rclpy.ok() and not node._task_completed:
                time.sleep(0.1)
            
            if not rclpy.ok():
                break
            
    except (KeyboardInterrupt, EOFError):
        node.get_logger().info("Interrupted. Terminating node...")
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
