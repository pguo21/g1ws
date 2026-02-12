# 数据流-ExecutorLayer 完整版

> **Version**: 2.3-Complete  
> **Date**: 2026-01-31  
> **对应设计文档**: 底层-轨迹规划层g1_motion_executor.md V2.3

---

## 1. 模块概览

### 1.1 文件结构

```
g1_motion/
├── include/g1_motion/
│   └── executor/
│       ├── g1_motion_executor.hpp          # 主类头文件
│       ├── trajectory_holders.hpp          # 轨迹 Holder 管理
│       ├── ik_joints_holder.hpp            # IK 解 Holder
│       ├── semantic_modules.hpp            # 语义模块 (IK/Planning)
│       ├── grasp_module.hpp                # Grasp 模块
│       ├── place_module.hpp                # Place 模块
│       └── ik_kinematic_functions.hpp      # IK 运动学
├── src/
│   ├── g1_motion_executor.cpp              # 主类实现 (~1541行)
│   ├── trajectory_holders.cpp              # Holder 实现
│   ├── semantic_modules.cpp                # 语义模块实现
│   └── grasp_place_modules.cpp             # Grasp/Place 实现
└── CMakeLists.txt
```

---

## 2. 核心类定义

### 2.1 G1MotionExecutor 主类

```cpp
namespace g1_motion::executor {

class G1MotionExecutor : public rclcpp::Node {
public:
    // ========== 类型别名 ==========
    using PlanMotionAction = g1_interfaces::action::PlanMotion;
    using ExecutionMotionAction = g1_interfaces::action::ExecutionMotion;
    using LeftArmAction = g1_interfaces::action::LeftArm;
    using RightArmAction = g1_interfaces::action::RightArm;
    using DualArmAction = g1_interfaces::action::DualArm;
    using SetBool = std_srvs::srv::SetBool;
    
    using GoalHandlePlanMotion = rclcpp_action::ServerGoalHandle<PlanMotionAction>;
    using GoalHandleExecutionMotion = rclcpp_action::ServerGoalHandle<ExecutionMotionAction>;
    
    // ========== 公共方法 ==========
    explicit G1MotionExecutor(const rclcpp::NodeOptions& options);
    ~G1MotionExecutor();
    bool initialize();
    
private:
    // ========== 参数 ==========
    std::string left_arm_group_;           // "left_arm"
    std::string right_arm_group_;          // "right_arm"
    double ik_timeout_;                    // 0.1s
    int ik_attempts_;                      // 10
    double planning_time_;                 // 5.0s
    
    // ========== 状态 ==========
    ExecutorState state_{ExecutorState::IDLE};
    
    // ========== 模块 ==========
    std::unique_ptr<TrajectoryHolderManager> holder_manager_;
    std::unique_ptr<GraspModule> grasp_module_;
    std::unique_ptr<PlaceModule> place_module_;
    
    // ========== 执行轨迹 Holder ==========
    std::vector<TrajHolderEntry> traj_execute_holder_;  // 6段轨迹
    
    // ========== 当前关节状态 ==========
    std::vector<double> q_current_left_;
    std::vector<double> q_current_right_;
    g1_interfaces::msg::ArmStates current_arm_states_;
    std::mutex joint_state_mutex_;
    std::mutex arm_states_mutex_;
    
    // ========== Action Servers (Task → Executor) ==========
    rclcpp_action::Server<PlanMotionAction>::SharedPtr plan_motion_server_;
    rclcpp_action::Server<ExecutionMotionAction>::SharedPtr execution_motion_server_;
    
    // ========== Action Clients (Executor → Controlros) ==========
    rclcpp_action::Client<LeftArmAction>::SharedPtr left_arm_client_;
    rclcpp_action::Client<RightArmAction>::SharedPtr right_arm_client_;
    rclcpp_action::Client<DualArmAction>::SharedPtr dual_arm_client_;
    
    // ========== Service Client ==========
    rclcpp::Client<SetBool>::SharedPtr gripper_service_client_;
    
    // ========== Publishers/Subscribers ==========
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_executor_status_;
    rclcpp::Subscription<sensor_msgs::msg::JointState>::SharedPtr sub_joint_state_;
    rclcpp::Subscription<g1_interfaces::msg::ArmStates>::SharedPtr sub_arm_states_;
    
    // ========== 常量 ==========
    static constexpr int MAX_RETRY_COUNT = 3;
};
```

### 2.2 状态枚举

```cpp
enum class ExecutorState {
    IDLE = 0,           // 空闲，等待任务
    IK_SOLVING,         // IK 求解中
    INIT_PLANNING,      // init 阶段规划中
    EVAL_PLANNING,      // evaluate 阶段规划中
    EXECUTING,          // 轨迹执行中
    FINISHED,           // 完成
    ERROR               // 错误
};

enum class ExecutionPhase {
    PHASE_IDLE = 0,
    PHASE_1_GRASP_APPROACH = 1,    // traj[0] + traj[1]
    PHASE_2_GRIPPER_CLOSE = 2,     // SetBool(false)
    PHASE_3_RETREAT_AND_APPROACH = 3,  // traj[2] + traj[3] + traj[4]
    PHASE_4_GRIPPER_OPEN = 4,      // SetBool(true)
    PHASE_5_PLACE_RETREAT = 5,     // traj[5]
    PHASE_COMPLETE = 6
};
```

---

## 3. 数据结构详解

### 3.1 TrajHolderEntry 结构

```cpp
struct TrajHolderEntry {
    // ===== traj_INFO =====
    g1_interfaces::msg::TrajInfo info;
    // 包含: object_INFO, action_INFO, action_COMP, traj_id
    
    // ===== traj_COMP =====
    g1_interfaces::msg::TrajComp comp;
    // 包含: traj_planner, plan_time, traj_distance
    
    // ===== traj_segment (V2.3 新增) =====
    g1_interfaces::msg::TrajSegment segment;
    // 包含: segment_type (FREE_SPACE/LINEAR_SEG1/LINEAR_SEG2), boundary_index
    
    // ===== traj_data =====
    g1_interfaces::msg::TrajData data;
    // 包含: joint_names, q_traj_start, q_traj_end, points[]
};
```

### 3.2 TrajHolder::Type 枚举

```cpp
enum class TrajHolder::Type {
    LINEAR,       // init 阶段 LINEAR 轨迹 (linear_traj_Holder)
    FREE_SPACE,   // evaluate 阶段 FREE_SPACE 轨迹 (free_traj_Holder)
    EXECUTION     // 融合后的执行轨迹 (exec_traj_Holder)
};
```

### 3.3 IKJointsHolderEntry 结构

```cpp
struct IKJointsHolderEntry {
    // ===== ikJoints_INFO =====
    g1_interfaces::msg::ObjectInfo object_info;
    g1_interfaces::msg::ActionInfo action_info;
    g1_interfaces::msg::ActionComp action_comp;
    int32_t q_sol_id;
    
    // ===== ikJoints_COMP =====
    g1_interfaces::msg::IKJointsComp cost;
    // 包含: cost_displ, cost_limit, cost_manip, cost_flip, cost_total
    
    // ===== q_sol_data =====
    g1_interfaces::msg::IKJointsData data;
    // 包含: joint_names, positions, velocities
};
```

### 3.4 TrajectoryHolderManager 统一管理器

```cpp
class TrajectoryHolderManager {
    IKJointsHolder ik_joints_holder_;      // IK解缓存
    TrajHolder linear_traj_holder_;         // LINEAR轨迹 (init阶段)
    TrajHolder free_traj_holder_;           // FREE_SPACE轨迹 (evaluate阶段)
    TrajHolder exec_traj_holder_;           // 融合后的执行轨迹
    
    // 方法
    IKJointsHolder& ikJointsHolder();
    TrajHolder& linearTrajHolder();
    TrajHolder& freeTrajHolder();
    TrajHolder& execTrajHolder();
    void onStageChange(int32_t old_stage_id, const std::string& export_dir);
    void clearAll();
};
```

---

## 4. 消息类型定义

### 4.1 PlanMotionAction

```yaml
# Goal
std_msgs/Header header
g1_interfaces/ActionInfo action_info    # {scene_id, stage_id, op_id}
g1_interfaces/ActionComp action_comp    # {type, stage, arm}
g1_interfaces/PlanTarget[] plan_target  # 目标列表

# Feedback
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/PlanStatus plan_status    # {info, progress}

# Result
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ObjectIKSorted[] object_ik_sorted  # init阶段
g1_interfaces/PlanMsg[] plan_msg                  # 规划消息
g1_interfaces/PlanOneInfo[] plan_info             # evaluate阶段
```

### 4.2 ExecutionMotionAction

```yaml
# Goal
std_msgs/Header header
g1_interfaces/PlanOneInfo plan_info_a   # LEFT arm (type_A)
g1_interfaces/PlanOneInfo plan_info_b   # RIGHT arm (type_B)

# Feedback
std_msgs/Header header_a
g1_interfaces/ActionInfo action_info_a
g1_interfaces/ActionComp action_comp_a
g1_interfaces/ExecuteStatus execute_status_a
std_msgs/Header header_b
g1_interfaces/ActionInfo action_info_b
g1_interfaces/ActionComp action_comp_b
g1_interfaces/ExecuteStatus execute_status_b

# Result
std_msgs/Header header_a
std_msgs/Header header_b
g1_interfaces/ExecuteMsg execute_msg_a
g1_interfaces/ExecuteMsg execute_msg_b
```

### 4.3 LeftArm/RightArm Action (传递给 Controlros)

```yaml
# Goal
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/TrajData traj_data        # 轨迹数据

# Feedback
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/TrajStatus traj_status    # 执行进度

# Result
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/ExecuteStatus execute_status
```

### 4.4 DualArmAction

```yaml
# Goal
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/TrajData traj_data_left
g1_interfaces/TrajData traj_data_right

# Feedback
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/TrajStatus traj_status_left
g1_interfaces/TrajStatus traj_status_right

# Result
std_msgs/Header header
g1_interfaces/ActionInfo action_info
g1_interfaces/ActionComp action_comp
g1_interfaces/ExecuteStatus execute_status_left
g1_interfaces/ExecuteStatus execute_status_right
```

---

## 5. 函数调用流程图

### 5.1 PlanMotionAction 处理流程

```mermaid
sequenceDiagram
    participant Task as Task Layer
    participant Exec as G1MotionExecutor
    participant GM as GraspModule
    participant PM as PlaceModule
    participant Holder as TrajectoryHolderManager
    
    Task->>Exec: PlanMotionAction Goal
    Note over Exec: handlePlanMotionGoal()
    Exec->>Exec: Check state == IDLE
    
    alt Goal Accepted
        Exec->>Exec: handlePlanMotionAccepted()
        Exec->>Exec: spawn thread
        Exec->>Exec: executePlanMotion()
        
        alt stage == "INIT"
            Exec->>Exec: processInitStage()
            Exec->>Exec: setState(INIT_PLANNING)
            
            alt type == "BOTH"
                Exec->>GM: init(action_info, action_comp, plan_targets, q_current)
                GM->>GM: IK求解 + RRT_CONNECT规划
                GM-->>Exec: {object_ik_sorted, plan_msgs}
                Exec->>PM: init(action_info, action_comp, plan_targets, q_current)
                PM-->>Exec: {object_ik_sorted, plan_msgs}
            else type == "GRASP"
                Exec->>GM: init(...)
                GM-->>Exec: {object_ik_sorted, plan_msgs}
            else type == "PLACE"
                Exec->>PM: init(...)
                PM-->>Exec: {object_ik_sorted, plan_msgs}
            end
            
        else stage == "EVALUATE"
            Exec->>Exec: processEvaluateStage()
            Exec->>Exec: setState(EVAL_PLANNING)
            
            alt type == "BOTH"
                Exec->>GM: evaluate(action_info, action_comp, plan_targets, q_current)
                GM->>GM: RRT_STAR规划
                GM-->>Exec: {plan_msgs}
                Exec->>PM: evaluate(...)
                PM-->>Exec: {plan_msgs}
            end
            
            Exec->>Exec: 构建 PlanOneInfo[]
        end
        
        Exec->>Exec: setState(FINISHED)
        Exec-->>Task: Result
        Exec->>Exec: setState(IDLE)
    end
```

### 5.2 ExecutionMotionAction 5阶段流程

```mermaid
sequenceDiagram
    participant Task as Task Layer
    participant Exec as G1MotionExecutor
    participant Ctrl as Controlros
    participant Grip as Gripper Service
    
    Task->>Exec: ExecutionMotionAction Goal
    Note over Exec: executeExecutionMotion()
    Exec->>Exec: setState(EXECUTING)
    
    alt has_a && has_b (DUAL ARM)
        Exec->>Exec: executeDualArmPhases(plan_info_a, plan_info_b)
        
        rect rgb(200, 230, 201)
            Note over Exec: trajSegmentParser(plan_info_a) → left_holder[6]
            Note over Exec: trajSegmentParser(plan_info_b) → right_holder[6]
        end
        
        rect rgb(255, 224, 178)
            Note over Exec: Phase 1: Grasp Approach
            Exec->>Exec: mergeTrajSegmentsFromHolder({0,1}, left_holder)
            Exec->>Exec: mergeTrajSegmentsFromHolder({0,1}, right_holder)
            Exec->>Ctrl: sendDualArmGoalWithRetry()
            Ctrl-->>Exec: {exec_left, exec_right}
        end
        
        rect rgb(179, 229, 252)
            Note over Exec: Phase 2: Gripper Close
            Exec->>Grip: SetBool(data=false) [LEFT]
            Exec->>Grip: SetBool(data=false) [RIGHT]
        end
        
        rect rgb(255, 224, 178)
            Note over Exec: Phase 3: Retreat + Approach
            Exec->>Exec: mergeTrajSegmentsFromHolder({2,3,4}, left_holder)
            Exec->>Exec: mergeTrajSegmentsFromHolder({2,3,4}, right_holder)
            Exec->>Ctrl: sendDualArmGoalWithRetry()
        end
        
        rect rgb(179, 229, 252)
            Note over Exec: Phase 4: Gripper Open
            Exec->>Grip: SetBool(data=true) [LEFT]
            Exec->>Grip: SetBool(data=true) [RIGHT]
        end
        
        rect rgb(255, 224, 178)
            Note over Exec: Phase 5: Place Retreat
            Note over Exec: left_holder[5].data
            Note over Exec: right_holder[5].data
            Exec->>Ctrl: sendDualArmGoalWithRetry()
        end
        
    else has_a (LEFT ARM only)
        Exec->>Exec: executeSingleArmPhases("LEFT", plan_info_a)
        Note over Exec: 同上5阶段，使用 left_arm_client_
        
    else has_b (RIGHT ARM only)
        Exec->>Exec: executeSingleArmPhases("RIGHT", plan_info_b)
        Note over Exec: 同上5阶段，使用 right_arm_client_
    end
    
    Exec->>Exec: setState(FINISHED)
    Exec-->>Task: Result
    Exec->>Exec: setState(IDLE)
```

---

## 6. 轨迹分段详解 (trajSegmentParser)

### 6.1 6段轨迹结构

```
traj_execute_holder_[6]:
┌─────────────────────────────────────────────────────────────────┐
│ [0] grasp FREE_SPACE    │ q_start → q_offset (OMPL)            │
├─────────────────────────────────────────────────────────────────┤
│ [1] grasp LINEAR_SEG1   │ q_offset → q_target (Pilz, approach)  │
├─────────────────────────────────────────────────────────────────┤
│ [2] grasp LINEAR_SEG2   │ q_target → q_offset (Pilz, retreat)   │
├─────────────────────────────────────────────────────────────────┤
│ [3] place FREE_SPACE    │ q_offset → q_offset' (OMPL)           │
├─────────────────────────────────────────────────────────────────┤
│ [4] place LINEAR_SEG1   │ q_offset' → q_target' (Pilz, approach)│
├─────────────────────────────────────────────────────────────────┤
│ [5] place LINEAR_SEG2   │ q_target' → q_offset' (Pilz, retreat) │
└─────────────────────────────────────────────────────────────────┘
```

### 6.2 分段算法流程

```cpp
int trajSegmentParser(const PlanOneInfo& plan_info) {
    traj_execute_holder_.clear();
    
    // ========== 方法 1: 按 action_type 查找独立轨迹 ==========
    auto grasp_free = holder_manager_->execTrajHolder().find(stage_id, object_id, "GRASP_FREE");
    auto grasp_linear = holder_manager_->execTrajHolder().find(stage_id, object_id, "GRASP_LINEAR");
    auto place_free = holder_manager_->execTrajHolder().find(stage_id, object_id, "PLACE_FREE");
    auto place_linear = holder_manager_->execTrajHolder().find(stage_id, object_id, "PLACE_LINEAR");
    
    if (grasp_free && grasp_linear && place_free && place_linear) {
        // [0] grasp FREE_SPACE
        traj_execute_holder_.push_back(*grasp_free);
        
        // [1] & [2] grasp LINEAR - 按 boundary_index 分割
        splitLinearTrajectory(*grasp_linear);
        
        // [3] place FREE_SPACE
        traj_execute_holder_.push_back(*place_free);
        
        // [4] & [5] place LINEAR - 按 boundary_index 分割
        splitLinearTrajectory(*place_linear);
        
        return 6;
    }
    
    // ========== 方法 2: 从单条轨迹分割 ==========
    auto entry = holder_manager_->execTrajHolder().findByTrajId(plan_info.traj_id);
    if (entry && entry->segment.boundary_index > 0) {
        splitLinearTrajectory(*entry);
    } else {
        traj_execute_holder_.push_back(*entry);
    }
    
    // 填充至6段
    while (traj_execute_holder_.size() < 6) {
        TrajHolderEntry empty;
        traj_execute_holder_.push_back(empty);
    }
    
    return traj_execute_holder_.size();
}
```

### 6.3 splitLinearTrajectory 分割函数

```cpp
void splitLinearTrajectory(const TrajHolderEntry& entry) {
    size_t boundary = entry.segment.boundary_index;
    
    // SEG1: points[0] ~ points[boundary] (offset → target)
    TrajHolderEntry seg1;
    seg1.segment.segment_type = TrajSegment::LINEAR_SEG1;
    for (size_t i = 0; i <= boundary; ++i) {
        seg1.data.points.push_back(entry.data.points[i]);
    }
    traj_execute_holder_.push_back(seg1);
    
    // SEG2: points[boundary] ~ points[end] (target → offset)
    TrajHolderEntry seg2;
    seg2.segment.segment_type = TrajSegment::LINEAR_SEG2;
    for (size_t i = boundary; i < entry.data.points.size(); ++i) {
        seg2.data.points.push_back(entry.data.points[i]);
    }
    traj_execute_holder_.push_back(seg2);
}
```

---

## 7. 阶段融合规则

### 7.1 Phase 1: Grasp Approach

```cpp
// 融合 traj[0] + traj[1]
phase1_traj = mergeTrajSegmentsFromHolder({0, 1}, holder);

// 执行逻辑
if (!phase1_traj.points.empty()) {
    exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase1_traj);
    if (!exec_status.success) {
        return ERROR;
    }
}
```

### 7.2 Phase 2: Gripper Close

```cpp
// 调用 Gripper 服务
callGripperService(arm, false);  // data=false → CLOSE
```

### 7.3 Phase 3: Retreat + Approach

```cpp
// 融合 traj[2] + traj[3] + traj[4]
phase3_traj = mergeTrajSegmentsFromHolder({2, 3, 4}, holder);

// 执行逻辑
if (!phase3_traj.points.empty()) {
    exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase3_traj);
}
```

### 7.4 Phase 4: Gripper Open

```cpp
// 调用 Gripper 服务
callGripperService(arm, true);  // data=true → OPEN
```

### 7.5 Phase 5: Place Retreat

```cpp
// 单独 traj[5]
phase5_traj = holder[5].data;

if (!phase5_traj.points.empty()) {
    exec_status = sendTrajWithRetry(arm, action_info, action_comp, phase5_traj);
}
```

---

## 8. 轨迹融合详解

### 8.1 mergeTrajSegmentsFromHolder 函数

```cpp
TrajData mergeTrajSegmentsFromHolder(
    const std::vector<size_t>& segment_indices,
    const std::vector<TrajHolderEntry>& holder) 
{
    TrajData merged;
    double time_offset = 0.0;
    
    for (size_t idx : segment_indices) {
        if (idx < holder.size()) {
            const auto& seg = holder[idx];
            
            // 第一段: 初始化 joint_names 和 q_traj_start
            if (merged.joint_names.empty()) {
                merged.joint_names = seg.data.joint_names;
                merged.q_traj_start = seg.data.q_traj_start;
            }
            
            // 添加点并调整时间戳
            for (const auto& pt : seg.data.points) {
                auto new_pt = pt;
                double pt_time = pt.time_from_start.sec + 
                                 pt.time_from_start.nanosec * 1e-9;
                double new_time = time_offset + pt_time;
                new_pt.time_from_start.sec = static_cast<int32_t>(new_time);
                new_pt.time_from_start.nanosec = 
                    static_cast<uint32_t>((new_time - new_pt.time_from_start.sec) * 1e9);
                merged.points.push_back(new_pt);
            }
            
            // 更新时间偏移
            if (!seg.data.points.empty()) {
                const auto& last_pt = seg.data.points.back();
                time_offset += last_pt.time_from_start.sec + 
                               last_pt.time_from_start.nanosec * 1e-9;
            }
            
            // 更新终点
            merged.q_traj_end = seg.data.q_traj_end;
        }
    }
    
    return merged;
}
```

---

## 9. 重试机制

### 9.1 单臂重试 (sendTrajWithRetry)

```cpp
ExecuteStatus sendTrajWithRetry(
    const std::string& arm,
    const ActionInfo& action_info,
    const ActionComp& action_comp,
    const TrajData& traj_data)
{
    ExecuteStatus result;
    result.success = false;
    
    for (int retry = 0; retry <= MAX_RETRY_COUNT; ++retry) {
        // 发送轨迹
        if (arm == "LEFT") {
            result = sendLeftArmGoal(action_info, action_comp, traj_data);
        } else {
            result = sendRightArmGoal(action_info, action_comp, traj_data);
        }
        
        // 成功返回
        if (result.success) {
            return result;
        }
        
        // 检查是否可重试
        if (result.retryable == "retryable") {
            continue;  // 重试
        } else if (result.retryable == "cannot retry") {
            return result;  // 不可重试，直接返回
        } else {
            return result;  // "none" 或其他
        }
    }
    
    RCLCPP_ERROR(get_logger(), "Max retries exceeded");
    return result;
}
```

### 9.2 双臂重试 (sendDualArmGoalWithRetry)

```cpp
std::pair<ExecuteStatus, ExecuteStatus> sendDualArmGoalWithRetry(
    const ActionInfo& action_info,
    const ActionComp& action_comp,
    const TrajData& traj_data_left,
    const TrajData& traj_data_right)
{
    ExecuteStatus result_left, result_right;
    
    for (int retry = 0; retry <= MAX_RETRY_COUNT; ++retry) {
        // 发送双臂轨迹
        auto [exec_left, exec_right] = sendDualArmGoal(
            action_info, action_comp, traj_data_left, traj_data_right);
        
        result_left = exec_left;
        result_right = exec_right;
        
        // 双臂都成功
        if (result_left.success && result_right.success) {
            return {result_left, result_right};
        }
        
        // 检查是否可重试 (只要有一个可重试就重试整个双臂)
        bool left_retryable = (result_left.retryable == "retryable");
        bool right_retryable = (result_right.retryable == "retryable");
        
        if (left_retryable || right_retryable) {
            continue;  // 重试
        }
        
        // 不可重试
        return {result_left, result_right};
    }
    
    return {result_left, result_right};
}
```

---

## 10. 通信接口总览

### 10.1 Action 接口

| Action 名称 | 类型 | 方向 | 描述 |
|------------|------|------|------|
| `/plan_motion_action` | PlanMotionAction | Server | 接收规划请求 (Task→Executor) |
| `/execution_motion_action` | ExecutionMotionAction | Server | 接收执行请求 (Task→Executor) |
| `/left_arm_controller/execute` | LeftArmAction | Client | 发送左臂轨迹 (Executor→Controlros) |
| `/right_arm_controller/execute` | RightArmAction | Client | 发送右臂轨迹 (Executor→Controlros) |
| `/dual_arm_controller/execute` | DualArmAction | Client | 发送双臂轨迹 (Executor→Controlros) |

### 10.2 Service 接口

| Service 名称 | 类型 | 方向 | 描述 |
|-------------|------|------|------|
| `/set_gripper` | SetBool | Client | 夹爪控制 (true=OPEN, false=CLOSE) |

### 10.3 Topic 接口

| Topic 名称 | 类型 | 方向 | 描述 |
|-----------|------|------|------|
| `executor/status` | std_msgs/String | Publisher | 状态发布 |
| `joint_states` | sensor_msgs/JointState | Subscriber | 关节状态 |
| `arm_states` | g1_interfaces/ArmStates | Subscriber | 手臂状态 |

---

## 11. 完整数据流图

```mermaid
flowchart TB
    subgraph TaskLayer["Task Layer"]
        Task[g1_strategy_task]
    end
    
    subgraph ExecutorLayer["Executor Layer"]
        subgraph ActionServers["Action Servers"]
            PMS[plan_motion_server_]
            EMS[execution_motion_server_]
        end
        
        subgraph Processing["Processing Functions"]
            PIS[processInitStage]
            PES[processEvaluateStage]
            TSP[trajSegmentParser]
            ESP[executeSingleArmPhases]
            EDP[executeDualArmPhases]
        end
        
        subgraph Modules["Semantic Modules"]
            GM[GraspModule]
            PM[PlaceModule]
            SIK[SemanticIKOptimal]
            SPP[SemanticPathPlanning]
        end
        
        subgraph Holders["Trajectory Holders"]
            IKH[ikJointsHolder]
            LTH[linearTrajHolder]
            FTH[freeTrajHolder]
            ETH[execTrajHolder]
            TEH[traj_execute_holder_]
        end
        
        subgraph ActionClients["Action Clients"]
            LAC[left_arm_client_]
            RAC[right_arm_client_]
            DAC[dual_arm_client_]
        end
        
        subgraph Services["Service Clients"]
            GSC[gripper_service_client_]
        end
    end
    
    subgraph ControlrosLayer["Controlros Layer"]
        Ctrl[g1_motion_controlros]
    end
    
    %% Task → Executor
    Task -->|PlanMotionAction| PMS
    Task -->|ExecutionMotionAction| EMS
    
    %% PlanMotion 流程
    PMS --> PIS
    PMS --> PES
    PIS --> GM
    PIS --> PM
    PES --> GM
    PES --> PM
    
    %% Modules → Holders
    GM --> SIK
    GM --> SPP
    PM --> SIK
    PM --> SPP
    SIK --> IKH
    SPP --> LTH
    SPP --> FTH
    
    %% ExecutionMotion 流程
    EMS --> TSP
    TSP --> ETH
    TSP --> TEH
    EMS --> ESP
    EMS --> EDP
    
    %% 执行
    ESP --> LAC
    ESP --> RAC
    ESP --> GSC
    EDP --> DAC
    EDP --> GSC
    
    %% Executor → Controlros
    LAC -->|LeftArmAction| Ctrl
    RAC -->|RightArmAction| Ctrl
    DAC -->|DualArmAction| Ctrl
    GSC -->|SetBool| Ctrl
```

---

## 12. 错误处理规则

### 12.1 retryable 字段规则

| 情况 | retryable 值 | 描述 |
|------|-------------|------|
| 成功 | `"none"` | 执行成功，无需重试 |
| 超时 | `"retryable"` | Goal/Result 超时，可重试 |
| 路径偏差 | `"retryable"` | PATH_TOLERANCE_VIOLATED |
| Goal 被拒绝 | `"cannot retry"` | 状态不满足 |
| 服务不可用 | `"cannot retry"` | Action Server 不可用 |

### 12.2 ExecuteStatus 结构

```cpp
struct ExecuteStatus {
    uint8_t current_phase;      // ExecutionPhase 枚举值
    ObjectInfo object_info;     // 当前操作的物体
    std::string info;           // 状态描述
    bool success;               // 是否成功
    float time_use;             // 耗时
    std::string retryable;      // "none" / "retryable" / "cannot retry"
    ArmStates arm_states;       // 手臂状态 (C2 新增)
};
```

---

## 13. 参数配置

```yaml
# g1_motion_executor 参数
left_arm_group: "left_arm"
right_arm_group: "right_arm"
ik_timeout: 0.1          # IK 求解超时 (秒)
ik_attempts: 10          # IK 求解尝试次数
planning_time: 5.0       # 规划超时 (秒)
```

---

## 14. 函数签名速查

### 14.1 Action Server 回调

```cpp
// PlanMotion
rclcpp_action::GoalResponse handlePlanMotionGoal(uuid, goal);
rclcpp_action::CancelResponse handlePlanMotionCancel(goal_handle);
void handlePlanMotionAccepted(goal_handle);
void executePlanMotion(goal_handle);

// ExecutionMotion
rclcpp_action::GoalResponse handleExecutionMotionGoal(uuid, goal);
rclcpp_action::CancelResponse handleExecutionMotionCancel(goal_handle);
void handleExecutionMotionAccepted(goal_handle);
void executeExecutionMotion(goal_handle);
```

### 14.2 Processing Functions

```cpp
// PlanMotion 处理
std::pair<vector<ObjectIKSorted>, vector<PlanMsg>>
processInitStage(action_info, action_comp, plan_targets, goal_handle);

std::pair<vector<PlanMsg>, vector<PlanOneInfo>>
processEvaluateStage(action_info, action_comp, plan_targets, goal_handle);

// ExecutionMotion 处理
int trajSegmentParser(const PlanOneInfo& plan_info);
void splitLinearTrajectory(const TrajHolderEntry& entry);

ExecuteMsg executeSingleArmPhases(
    const std::string& arm,
    const PlanOneInfo& plan_info,
    goal_handle);

std::pair<ExecuteMsg, ExecuteMsg> executeDualArmPhases(
    const PlanOneInfo& plan_info_a,
    const PlanOneInfo& plan_info_b,
    goal_handle);
```

### 14.3 轨迹处理

```cpp
TrajData mergeTrajSegments(const vector<size_t>& indices);
TrajData mergeTrajSegmentsFromHolder(const vector<size_t>& indices, const vector<TrajHolderEntry>& holder);
```

### 14.4 重试与发送

```cpp
ExecuteStatus sendTrajWithRetry(arm, action_info, action_comp, traj_data);
std::pair<ExecuteStatus, ExecuteStatus> sendDualArmGoalWithRetry(action_info, action_comp, traj_left, traj_right);

ExecuteStatus sendLeftArmGoal(action_info, action_comp, traj_data);
ExecuteStatus sendRightArmGoal(action_info, action_comp, traj_data);
std::pair<ExecuteStatus, ExecuteStatus> sendDualArmGoal(action_info, action_comp, traj_left, traj_right);

bool callGripperService(const std::string& arm, bool open);
```

### 14.5 工具函数

```cpp
vector<double> getCurrentJoints(const std::string& arm);
std::string stateToString(ExecutorState state);
std::string phaseToString(ExecutionPhase phase);
void setState(ExecutorState state);
ExecuteStatus createExecuteStatus(phase, object_info, info, success);
TrajData getTrajDataFromHolder(traj_id, arm);
int32_t generateOpId();
```

### 14.6 Feedback 函数

```cpp
void sendPlanMotionFeedback(goal_handle, action_info, action_comp, plan_status);
void sendExecutionMotionFeedback(goal_handle,
    action_info_a, action_comp_a, status_a,
    action_info_b, action_comp_b, status_b);
```

---

## 15. 文档版本历史

| 版本 | 日期 | 修改内容 |
|-----|------|---------|
| V2.3-Complete | 2026-01-31 | 完整版数据流文档 |
| - | - | 包含所有模块、函数、消息、数据结构 |
| - | - | 包含 trajSegmentParser 两种方法 |
| - | - | 包含 executeDualArmPhases 实现 |
| - | - | 包含 mergeTrajSegmentsFromHolder |
| - | - | 包含 sendDualArmGoalWithRetry |
