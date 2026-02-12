"""
g1_strategy.utils
=================

G1 Strategy 工具模块集合

Interface 层模块 (g1_strategy_interface 使用):
- point_assign: 核心函数 pointAssigned()
- set_mode: 模块 B.1 set_mode()
- scene_id: scene_id 管理

Task 层模块 (g1_strategy_task 使用):
- pose_ops: Pose 操作 (listSys, offsetPose)
- work_zone: 工作区管理 (WorkZone)
- target_lists: glist/plist 数据结构
- task_functions: handlePTS(), assignedPTS()
- task_stages: Stage 1/2/3 执行逻辑

注意:
- handlePTS() 和 assignedPTS() 属于 Task 层
- pointAssigned() 属于 Interface 层
- 代价计算 (IK cost) 在 Executor 层完成，Task 层只使用排序结果
"""

# ============================================================
# Interface 层模块
# ============================================================

# point_assign: Interface 核心函数
from .point_assign import (
    pointAssigned,
    load_place_spots,
)

# set_mode: Interface 模块 B.1
from .set_mode import (
    set_mode,
    OperationMode,
    TaskType,
    ArmNum,
    InterfaceContext,
)

# scene_id: scene_id 管理
from .scene_id import (
    SceneIdManager,
    get_scene_id_manager,
)

# ============================================================
# Task 层模块
# ============================================================

# pose_ops: Task Pose 处理函数 (B.1 listSys, B.2 offsetPose)
from .pose_ops import (
    listSys,
    listSys_stamped,
    offsetPose,
    offsetPose_stamped,
)

# work_zone: Task 工作区变量 (A.2 workZone)
from .work_zone import (
    ZoneBoundary,
    ZoneType,
    ZoneData,
    WorkZoneManager,
    get_work_zone_manager,
    reset_work_zone_manager,
)

# target_lists: Task 抓取/放置列表 (A.1 glist, plist)
from .target_lists import (
    HOffset,
    GraspTargetItem,
    PlaceTargetItem,
    GraspList,
    PlaceList,
    TargetListManager,
)

# task_functions: Task 核心函数 (B.4 handlePTS, B.5 assignedPTS)
from .task_functions import (
    handlePTS,
    assignedPTS,
    reorder_by_ik_cost,
)

# task_stages: Task Stage 函数 (C.1, C.2, C.3)
from .task_stages import (
    StageStatus,
    StageResult,
    TaskStageManager,
)

# debug_publishers: Debug 数据发布管理
from .debug_publishers import (
    DebugPublisherManager,
    DebugDataBuilder,
    pose_stamped_to_dict,
    target_item_to_dict,
    zone_data_to_dict,
)


__all__ = [
    # Interface 层
    'pointAssigned',
    'load_place_spots',
    'set_mode',
    'OperationMode',
    'TaskType',
    'ArmNum',
    'InterfaceContext',
    'SceneIdManager',
    'get_scene_id_manager',
    # Task 层 - pose_ops
    'listSys',
    'listSys_stamped',
    'offsetPose',
    'offsetPose_stamped',
    # Task 层 - work_zone
    'ZoneBoundary',
    'ZoneType',
    'ZoneData',
    'WorkZoneManager',
    'get_work_zone_manager',
    'reset_work_zone_manager',
    # Task 层 - target_lists
    'HOffset',
    'GraspTargetItem',
    'PlaceTargetItem',
    'GraspList',
    'PlaceList',
    'TargetListManager',
    # Task 层 - task_functions
    'handlePTS',
    'assignedPTS',
    'reorder_by_ik_cost',
    # Task 层 - task_stages
    'StageStatus',
    'StageResult',
    'TaskStageManager',
    # Debug 发布
    'DebugPublisherManager',
    'DebugDataBuilder',
    'pose_stamped_to_dict',
    'target_item_to_dict',
    'zone_data_to_dict',
]
