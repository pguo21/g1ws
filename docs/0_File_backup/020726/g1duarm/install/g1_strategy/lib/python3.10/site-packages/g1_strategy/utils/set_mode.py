"""
g1_strategy.utils.set_mode
==========================

模式管理模块 (Interface 层)

根据 Interface 文档 V1.2 定义:
- B.1 set_mode(mode): AUTO/MANUAL 模式切换与 CLI 交互

工作流程 (全部在 set_mode 内完成):
1. 提示手动输入模式 (AUTO/MANUAL) - 由调用者提供
2. 询问 armNUM (CLI 输入)
3. 询问 task_Type (CLI 输入)
4. [MANUAL] 询问抓取点 (CLI 输入)
5. 调用 pointAssigned() 获取 grasp_Target[] 和 place_Target[]
6. 递增 scene_id
7. 调用 StrategyTaskAction

注意: 此模块需要访问节点的上下文 (YOLO 缓存、配置、scene_id_manager、action_client)
      通过 InterfaceContext 类传递
"""

from typing import Optional, Callable, Any, List
from enum import Enum


class OperationMode(Enum):
    """操作模式枚举"""
    AUTO = "AUTO"
    MANUAL = "MANUAL"


class TaskType(Enum):
    """任务类型枚举"""
    GRASP = "GRASP"
    PLACE = "PLACE"
    GRASP_PLACE = "GRASP_PLACE"


class ArmNum(Enum):
    """手臂数量枚举"""
    ONE = "ONE"
    MULTI = "MULTI"


class InterfaceContext:
    """
    Interface 节点上下文
    
    封装 set_mode() 需要访问的节点状态和回调
    """
    def __init__(
        self,
        get_yolo_data: Callable[[], List[Any]],
        get_place_spots_config: Callable[[], List[Any]],
        get_grasp_spots_config: Callable[[], List[Any]] = None,
        scene_id_manager: Any = None,
        action_client_callback: Callable[[dict], Any] = None,
        start_yolo_collection: Callable[[], None] = None,
        stop_yolo_collection: Callable[[], None] = None,
        trigger_yolo_detection: Callable[[], None] = None,
        logger: Any = None
    ):
        self.get_yolo_data = get_yolo_data
        self.get_place_spots_config = get_place_spots_config
        self.get_grasp_spots_config = get_grasp_spots_config
        self.scene_id_manager = scene_id_manager
        self.action_client_callback = action_client_callback
        self.start_yolo_collection = start_yolo_collection
        self.stop_yolo_collection = stop_yolo_collection
        self.trigger_yolo_detection = trigger_yolo_detection
        self.logger = logger
        
        # 缓存上次执行的参数
        self.arm_num: str = ""
        self.task_type: str = ""
    
    def log_info(self, msg: str) -> None:
        if self.logger:
            self.logger.info(msg)
        else:
            print(msg)
    
    def trigger_detection(self) -> None:
        """触发 YOLO 检测"""
        if self.trigger_yolo_detection:
            self.trigger_yolo_detection()
    
    def get_grasp_data(self) -> List[Any]:
        """获取抓取点数据 (MANUAL 模式从配置文件加载)"""
        if self.get_grasp_spots_config:
            return self.get_grasp_spots_config()
        return []


def set_mode(mode: str, context: InterfaceContext) -> str:
    """
    Interface 模块 B.1: set_mode(string mode)
    
    根据 Interface 文档，此函数内部完成完整的交互流程:
    
    1. 触发 AUTO / MANUAL 模式
    2. 询问 armNUM (CLI)
    3. 询问 task_Type (CLI)
    4. [MANUAL] 询问抓取点 (CLI)
    5. 调用 pointAssigned()
    6. 递增 scene_id
    7. 调用 StrategyTaskAction
    8. 输出 "Task Completed"
    
    Args:
        mode: "AUTO" 或 "MANUAL"
        context: InterfaceContext，包含节点状态和回调
        
    Returns:
        执行结果字符串 "Task Completed" 或错误信息
    """
    from .point_assign import pointAssigned
    
    mode_upper = mode.upper()
    
    if mode_upper == "AUTO":
        return _execute_auto_mode(context)
    elif mode_upper == "MANUAL":
        return _execute_manual_mode(context)
    else:
        return f"Mode ERROR: Invalid mode '{mode}'. Please use AUTO or MANUAL."


def _execute_auto_mode(context: InterfaceContext) -> str:
    """
    AUTO 模式执行
    
    流程:
    1. 询问 armNUM (CLI 输入) - ONE/MULTI 有不同逻辑
    2. 询问 task_Type (CLI 输入) - 目前只支持 GRASP_PLACE
    3. 调用 pointAssigned()
    4. 递增 scene_id
    5. 调用 StrategyTaskAction
    """
    from .point_assign import pointAssigned
    
    # Step 1: 询问 armNUM（循环直到输入有效）
    while True:
        context.log_info("AUTO Mode INFO: Please enter your arm number (ONE/MULTI):")
        arm_num_input = input().strip().upper()
        
        if arm_num_input in ["ONE", "MULTI"]:
            arm_num = arm_num_input
            context.arm_num = arm_num  # 缓存参数
            break
        else:
            context.log_info(f"AUTO Mode ERROR: Invalid arm number '{arm_num_input}'. Please enter ONE or MULTI.")
    
    # Step 2: 询问 task_Type（循环直到输入有效，目前只支持 GRASP_PLACE）
    while True:
        context.log_info("AUTO Mode INFO: Please enter your task type (GRASP_PLACE):")
        task_type_input = input().strip().upper()
        
        if task_type_input == "GRASP_PLACE":
            task_type = task_type_input
            context.task_type = task_type  # 缓存参数
            break
        elif task_type_input in ["GRASP", "PLACE"]:
            context.log_info(f"AUTO Mode ERROR: Task type '{task_type_input}' is not implemented yet. Please enter GRASP_PLACE.")
        else:
            context.log_info(f"AUTO Mode ERROR: Invalid task type '{task_type_input}'. Please enter GRASP_PLACE.")
    
    # Step 3: 调用 pointAssigned()
    # 注意：YOLO 数据收集由主循环的 _wait_for_yolo_data() 处理
    context.log_info("AUTO Mode INFO: Start to assign points")
    yolo_data = context.get_yolo_data()
    place_spots_config = context.get_place_spots_config()
    grasp_targets, place_targets = pointAssigned(yolo_data, place_spots_config)
    
    # 检查是否有目标
    if len(grasp_targets) == 0:
        return "AUTO Mode ERROR: No grasp targets from YOLO data. Terminating."
    
    # Step 4: 递增 scene_id
    scene_id = context.scene_id_manager.update_scene_id(force_increment=True)
    
    # Step 5: 构建 Goal 并调用 StrategyTaskAction
    goal = _build_strategy_task_goal(
        scene_id=scene_id,
        task_type=task_type,
        arm_num=arm_num,
        grasp_targets=grasp_targets,
        place_targets=place_targets
    )
    
    context.log_info("AUTO Mode INFO: Start to execute task")
    context.action_client_callback(goal)
    
    return "Task Completed"


def _execute_manual_mode(context: InterfaceContext) -> str:
    """
    MANUAL 模式执行
    
    流程:
    1. 询问 armNUM (CLI 输入) - ONE/MULTI 有不同逻辑
    2. 询问 task_Type (CLI 输入) - 目前只支持 GRASP_PLACE
    3. 从 graspSpots_test.yaml 加载抓取点 (不再手动输入)
    4. 使用 placeSpots.yaml 匹配放置点
    5. 调用 pointAssigned()
    6. 递增 scene_id
    7. 调用 StrategyTaskAction
    
    修改 (2026-02-05): MANUAL 模式直接从 graspSpots_test.yaml 加载抓取点
    """
    from .point_assign import pointAssigned
    
    # Step 1: 询问 armNUM（循环直到输入有效）
    while True:
        context.log_info("MANUAL Mode INFO: Please enter your arm number (ONE/MULTI):")
        arm_num_input = input().strip().upper()
        
        if arm_num_input in ["ONE", "MULTI"]:
            arm_num = arm_num_input
            context.arm_num = arm_num  # 缓存参数
            break
        else:
            context.log_info(f"MANUAL Mode ERROR: Invalid arm number '{arm_num_input}'. Please enter ONE or MULTI.")
    
    # Step 2: 询问 task_Type（循环直到输入有效，目前只支持 GRASP_PLACE）
    while True:
        context.log_info("MANUAL Mode INFO: Please enter your task type (GRASP_PLACE):")
        task_type_input = input().strip().upper()
        
        if task_type_input == "GRASP_PLACE":
            task_type = task_type_input
            context.task_type = task_type  # 缓存参数
            break
        elif task_type_input in ["GRASP", "PLACE"]:
            context.log_info(f"MANUAL Mode ERROR: Task type '{task_type_input}' is not implemented yet. Please enter GRASP_PLACE.")
        else:
            context.log_info(f"MANUAL Mode ERROR: Invalid task type '{task_type_input}'. Please enter GRASP_PLACE.")
    
    # Step 3: 从 graspSpots_test.yaml 加载抓取点
    context.log_info("MANUAL Mode INFO: Loading grasp points from graspSpots_test.yaml...")
    manual_grasp_input = context.get_grasp_data()
    
    if len(manual_grasp_input) == 0:
        return "MANUAL Mode ERROR: No grasp points found in graspSpots_test.yaml. Terminating."
    
    # 显示加载的抓取点
    context.log_info(f"MANUAL Mode INFO: Loaded {len(manual_grasp_input)} grasp point(s):")
    for i, item in enumerate(manual_grasp_input):
        pos = item['pose_stamped'].pose.position
        context.log_info(f"  [{i+1}] id={item['object_id']}, name={item['name']}, type={item['type']}, "
                        f"pos=({pos.x:.3f}, {pos.y:.3f}, {pos.z:.3f}), conf={item['confidence']:.3f}")
    
    # Step 4: 使用 placeSpots.yaml 获取放置点配置
    place_config = context.get_place_spots_config()
    context.log_info(f"MANUAL Mode INFO: Using {len(place_config)} place spot(s) from placeSpots.yaml")
    
    # Step 5: 调用 pointAssigned() - 使用 yaml 配置
    context.log_info("MANUAL Mode INFO: Start to assign points")
    grasp_targets, place_targets = pointAssigned(manual_grasp_input, place_config)
    
    context.log_info(f"MANUAL Mode INFO: Generated {len(grasp_targets)} grasp target(s), {len(place_targets)} place target(s)")
    
    # Step 6: 递增 scene_id
    scene_id = context.scene_id_manager.update_scene_id(force_increment=True)
    
    # Step 7: 构建 Goal 并调用 StrategyTaskAction
    goal = _build_strategy_task_goal(
        scene_id=scene_id,
        task_type=task_type,
        arm_num=arm_num,
        grasp_targets=grasp_targets,
        place_targets=place_targets
    )
    
    context.log_info("MANUAL Mode INFO: Start to execute task")
    context.action_client_callback(goal)
    
    return "Task Completed"


def _build_strategy_task_goal(
    scene_id: int,
    task_type: str,
    arm_num: str,
    grasp_targets: List[Any],
    place_targets: List[Any]
) -> dict:
    """
    构建 StrategyTaskAction Goal
    
    Goal 结构:
    - header: std_msgs/Header
    - scene_id: int32
    - task_type: string (GRASP/PLACE/GRASP_PLACE)
    - arm_num: string (ONE/MULTI)
    - grasp_targets: GraspTarget[]
    - place_targets: PlaceTarget[]
    """
    import time
    
    goal = {
        'header': {
            'stamp': time.time(),
            'frame_id': 'torso_link'
        },
        'scene_id': scene_id,
        'task_type': task_type,
        'arm_num': arm_num,
        'grasp_targets': grasp_targets,
        'place_targets': place_targets
    }
    
    return goal
