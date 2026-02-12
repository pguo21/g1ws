# ExecuteStatus: 对应文档 execute_Status<object_INFO, timeUSE, string>
# 轨迹执行结果/状态信息 (V2.3)

# ===== 执行阶段常量 (V2.3) =====
uint8 PHASE_IDLE = 0               # 空闲
uint8 PHASE_1_GRASP_APPROACH = 1   # 阶段1: Grasp 接近
uint8 PHASE_2_GRIPPER_CLOSE = 2    # 阶段2: Gripper 关闭
uint8 PHASE_3_RETREAT_APPROACH = 3 # 阶段3: Grasp 离开 + Place 接近
uint8 PHASE_4_GRIPPER_OPEN = 4     # 阶段4: Gripper 打开
uint8 PHASE_5_PLACE_RETREAT = 5    # 阶段5: Place 离开
uint8 PHASE_COMPLETE = 6           # 执行完成

# ===== 文档定义字段 =====
ObjectInfo object_info   # object_INFO<object_id, class>
float32 time_use         # 轨迹开始执行了多久 (seconds)
string info              # 反馈的信息 INFO

# ===== 扩展字段 =====
uint8 current_phase      # 当前执行阶段 (V2.3)
bool success
ErrMsg err
ArmStates arm_states
string retryable         # "none", "retryable", "cannot retry"
