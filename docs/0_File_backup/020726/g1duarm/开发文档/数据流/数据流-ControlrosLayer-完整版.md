# 数据流-ControlrosLayer 完整版

> **Version**: 2.3-Complete  
> **Date**: 2026-01-31  
> **对应设计文档**: 底层-轨迹执行层g1_motion_controlros.md

---

## 1. 模块概览

### 1.1 文件结构

```
g1_motion/
├── include/g1_motion/control/
│   ├── g1_motion_controlros.hpp        # 主类头文件 (~407行)
│   └── g1/
│       └── g1_motion_switch_client.hpp # LC模式切换客户端
├── src/
│   └── g1_motion_controlros.cpp        # 主类实现 (~2126行)
└── config/
    └── g1_joint_config.yaml            # 关节配置文件
```

### 1.2 节点职责

- 接收 Executor 层轨迹并执行
- 管理机器人状态机 (HOME_STATE / GRASP_PLACE_STATE)
- 发布底层控制指令 (/lowcmd 或 /arm_sdk)
- 发布关节状态 (/joint_states)
- 提供状态切换服务

---

## 2. 核心类定义

### 2.1 G1MotionControlRos 主类

```cpp
namespace g1_control {

class G1MotionControlRos : public rclcpp::Node {
public:
    explicit G1MotionControlRos(const rclcpp::NodeOptions& options, 
                                 std::string config_file_path);
    ~G1MotionControlRos();
    void GracefulShutdown();
    
private:
    // ========== 模式枚举 ==========
    enum ControlMode { LC_MODE, HC_MODE };
    enum ModeTransitionState { MODE_STABLE, MODE_SWITCHING };
    enum RobotState { HOME_STATE, GRASP_PLACE_STATE };
    enum GraspPlaceSubState { GP_TRANSITION, GP_HOLD, GP_PLANEXE };
    
    // ========== 配置 ==========
    std::string config_file_path_;
    ControlMode control_mode_;
    ControlMode target_control_mode_;
    
    // ========== 状态 ==========
    RobotState robot_state_;
    GraspPlaceSubState gp_sub_state_;
    ModeTransitionState mode_transition_state_{MODE_STABLE};
    bool state_initialized_{false};
    
    // ========== 关节位置 ==========
    std::array<float, G1_NUM_MOTOR> home_mode_positions_;        // HOME 姿态
    std::array<float, G1_NUM_MOTOR> grasp_place_positions_;      // GP Ready 姿态
    std::array<float, G1_NUM_MOTOR> locked_positions_;           // 当前锁定位置 (LP)
    std::array<float, G1_NUM_MOTOR> q_ref_;                      // 当前参考位置
    std::array<float, G1_NUM_MOTOR> initial_arm_positions_;      // 启动时初始位置
    
    // ========== 数据缓冲区 ==========
    DataBuffer<MotorState> motor_state_buffer_;
    DataBuffer<MotorCommand> motor_command_buffer_;
    DataBuffer<ImuState> imu_state_buffer_;
    
    // ========== 轨迹执行状态 ==========
    // 左臂
    std::shared_ptr<GoalHandleLeftArm> left_goal_handle_;
    trajectory_msgs::msg::JointTrajectory left_trajectory_;
    g1_interfaces::msg::ActionInfo left_action_info_;
    g1_interfaces::msg::ActionComp left_action_comp_;
    bool left_trajectory_executing_{false};
    rclcpp::Time left_trajectory_start_time_;
    
    // 右臂
    std::shared_ptr<GoalHandleRightArm> right_goal_handle_;
    trajectory_msgs::msg::JointTrajectory right_trajectory_;
    g1_interfaces::msg::ActionInfo right_action_info_;
    g1_interfaces::msg::ActionComp right_action_comp_;
    bool right_trajectory_executing_{false};
    rclcpp::Time right_trajectory_start_time_;
    
    // 双臂
    std::shared_ptr<GoalHandleDualArm> dual_arm_goal_handle_;
    trajectory_msgs::msg::JointTrajectory dual_arm_left_trajectory_;
    trajectory_msgs::msg::JointTrajectory dual_arm_right_trajectory_;
    g1_interfaces::msg::ActionInfo dual_arm_action_info_;
    g1_interfaces::msg::ActionComp dual_arm_action_comp_;
    bool dual_arm_trajectory_executing_{false};
    rclcpp::Time dual_arm_trajectory_start_time_;
    
    // ========== HC 模式权重控制 ==========
    float hc_weight_{0.0f};
    bool hc_weight_transitioning_{false};
    bool hc_weight_enable_target_{false};
    rclcpp::Time hc_weight_transition_start_;
    const double HC_WEIGHT_TRANSITION_TIME = 1.5;
    
    // ========== 超时 ==========
    rclcpp::Time last_trajectory_end_time_;
    const double PLAN_EXECUTION_TIMEOUT = 300.0;  // 5 minutes
    
    // ========== 互斥锁 ==========
    std::mutex trajectory_mutex_;
    std::mutex control_state_mutex_;
};
```

---

## 3. 常量定义

```cpp
namespace g1_control {

// 电机数量
constexpr int G1_NUM_MOTOR = 29;
constexpr int WEIGHT_GATE_INDEX = 29;  // HC_Mode 权重通道

// 控制频率
constexpr double CONTROL_DT = 0.002;      // 2ms 控制周期
constexpr double PUBLISH_DT_HC = 0.020;   // 20ms HC模式发布周期
constexpr double PUBLISH_DT_LC = 0.002;   // 2ms LC模式发布周期

// HC模式双臂关节索引 (14 DOF)
constexpr std::array<int, 14> HC_ARM_JOINTS = {
    15, 16, 17, 18, 19, 20, 21,  // Left arm (7)
    22, 23, 24, 25, 26, 27, 28   // Right arm (7)
};

// 腰部关节索引 (3 DOF)
constexpr std::array<int, 3> WAIST_JOINTS = {12, 13, 14};

// 增益
const float HC_ARM_KP = 60.0f;
const float HC_ARM_KD = 1.5f;
constexpr float ARM_VELOCITY_LIMIT = 20.0f;  // rad/s
}
```

---

## 4. 数据结构

### 4.1 DataBuffer 线程安全缓冲区

```cpp
template <typename T>
class DataBuffer {
public:
    void SetData(const T& new_data);
    std::shared_ptr<const T> GetData();
    void Clear();
    
private:
    std::shared_ptr<T> data_;
    std::shared_mutex mutex_;
};
```

### 4.2 MotorState 结构

```cpp
struct MotorState {
    std::array<float, G1_NUM_MOTOR> q_meas;   // 实际关节位置
    std::array<float, G1_NUM_MOTOR> dq_meas;  // 实际关节速度
};
```

### 4.3 MotorCommand 结构

```cpp
struct MotorCommand {
    std::array<float, G1_NUM_MOTOR> q_target;   // 目标位置
    std::array<float, G1_NUM_MOTOR> dq_target;  // 目标速度
    std::array<float, G1_NUM_MOTOR> kp;         // 位置增益
    std::array<float, G1_NUM_MOTOR> kd;         // 速度增益
    std::array<float, G1_NUM_MOTOR> tau_ff;     // 前馈力矩
};
```

### 4.4 ImuState 结构

```cpp
struct ImuState {
    std::array<float, 3> rpy;    // Roll, Pitch, Yaw
    std::array<float, 3> omega;  // 角速度
};
```

### 4.5 G1JointIndex 枚举

```cpp
enum G1JointIndex {
    // Left Leg (6)
    LEFT_HIP_PITCH = 0, LEFT_HIP_ROLL, LEFT_HIP_YAW,
    LEFT_KNEE, LEFT_ANKLE_PITCH, LEFT_ANKLE_ROLL,
    
    // Right Leg (6)
    RIGHT_HIP_PITCH = 6, RIGHT_HIP_ROLL, RIGHT_HIP_YAW,
    RIGHT_KNEE, RIGHT_ANKLE_PITCH, RIGHT_ANKLE_ROLL,
    
    // Waist (3)
    WAIST_YAW = 12, WAIST_ROLL, WAIST_PITCH,
    
    // Left Arm (7)
    LEFT_SHOULDER_PITCH = 15, LEFT_SHOULDER_ROLL, LEFT_SHOULDER_YAW,
    LEFT_ELBOW, LEFT_WRIST_ROLL, LEFT_WRIST_PITCH, LEFT_WRIST_YAW,
    
    // Right Arm (7)
    RIGHT_SHOULDER_PITCH = 22, RIGHT_SHOULDER_ROLL, RIGHT_SHOULDER_YAW,
    RIGHT_ELBOW, RIGHT_WRIST_ROLL, RIGHT_WRIST_PITCH, RIGHT_WRIST_YAW
};
```

---

## 5. 状态机详解

### 5.1 RobotState 主状态机

```mermaid
stateDiagram-v2
    [*] --> HOME_STATE: LC_MODE 启动
    [*] --> GRASP_PLACE_STATE: HC_MODE 启动
    
    HOME_STATE --> GRASP_PLACE_STATE: Back2GPState 服务
    GRASP_PLACE_STATE --> HOME_STATE: Back2HomeState 服务
    
    state HOME_STATE {
        [*] --> 插值到HOME
        插值到HOME --> 等待5秒: 到达
        等待5秒 --> 自动切换GP: 超时
    }
    
    state GRASP_PLACE_STATE {
        [*] --> GP_TRANSITION
        GP_TRANSITION --> GP_HOLD: 插值完成
        GP_HOLD --> GP_PLANEXE: 接收轨迹
        GP_PLANEXE --> GP_HOLD: 轨迹完成
        GP_PLANEXE --> GP_TRANSITION: 超时
    }
```

### 5.2 GraspPlaceSubState 子状态

| 状态 | 描述 | 行为 |
|-----|------|------|
| GP_TRANSITION | 过渡中 | 从当前位置插值到 Ready Pose |
| GP_HOLD | 保持 | 保持 locked_positions_ |
| GP_PLANEXE | 执行 | 执行轨迹，发送 Feedback |

### 5.3 状态转换函数

```cpp
void TransitionToState(RobotState new_state) {
    if (new_state == GRASP_PLACE_STATE && robot_state_ != GRASP_PLACE_STATE) {
        // 1. 记录当前位置作为过渡起点
        auto motor_state = motor_state_buffer_.GetData();
        if (motor_state) {
            transition_start_positions_ = motor_state->q_meas;
        }
        
        // 2. 设置目标姿态
        if (control_mode_ == HC_MODE) {
            for (int idx : HC_ARM_JOINTS) {
                locked_positions_[idx] = grasp_place_positions_[idx];
            }
        } else {
            locked_positions_ = grasp_place_positions_;
        }
        
        // 3. 进入 GP_TRANSITION
        gp_sub_state_ = GP_TRANSITION;
        gp_transition_start_time_ = this->now();
    }
    
    robot_state_ = new_state;
}
```

---

## 6. 控制循环详解

### 6.1 TrajectoryControl (2ms 周期)

```cpp
void TrajectoryControl() {
    if (!state_initialized_) return;
    
    // 1. 执行状态机
    switch (robot_state_) {
        case HOME_STATE:
            ExecuteHomeState();
            break;
        case GRASP_PLACE_STATE:
            ExecuteGraspPlaceState();
            break;
    }
    
    // 2. 生成 MotorCommand
    MotorCommand cmd;
    cmd.q_target = q_ref_;
    cmd.dq_target.fill(0.0f);
    
    // 3. 设置增益
    if (control_mode_ == LC_MODE) {
        // 全身使用默认增益
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
            cmd.kp[i] = GetMotorKp(G1MotorType[i]);
            cmd.kd[i] = GetMotorKd(G1MotorType[i]);
        }
    } else {  // HC_MODE
        cmd.kp.fill(0.0f);
        cmd.kd.fill(0.0f);
        // 仅双臂设置增益
        for (int idx : HC_ARM_JOINTS) {
            cmd.kp[idx] = HC_ARM_KP;  // 60.0
            cmd.kd[idx] = HC_ARM_KD;  // 1.5
        }
    }
    
    cmd.tau_ff.fill(0.0f);
    motor_command_buffer_.SetData(cmd);
}
```

### 6.2 ExecuteHomeState

```cpp
void ExecuteHomeState() {
    const float transition_time = 1.0f;
    const float wait_time = 5.0f;
    
    if (!home_transition_started_) {
        home_transition_start_time_ = this->now();
        home_transition_started_ = true;
        home_reached_ = false;
    }
    
    if (!home_reached_) {
        // 阶段1: 插值到 home 位置
        float elapsed = (this->now() - home_transition_start_time_).seconds();
        float alpha = std::min(elapsed / transition_time, 1.0f);
        
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
            q_ref_[i] = transition_start_positions_[i] * (1.0f - alpha) 
                      + home_mode_positions_[i] * alpha;
        }
        
        if (alpha >= 1.0f) {
            // 检查是否到达
            float max_error = 0.0f;
            auto motor_state = motor_state_buffer_.GetData();
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                max_error = std::max(max_error, 
                    std::abs(motor_state->q_meas[i] - home_mode_positions_[i]));
            }
            
            if (max_error < 0.05f) {  // 3度
                home_reached_ = true;
                home_reached_time_ = this->now();
                locked_positions_ = home_mode_positions_;
            }
        }
    } else {
        // 阶段2: 保持并等待 5 秒
        q_ref_ = locked_positions_;
        
        float wait_elapsed = (this->now() - home_reached_time_).seconds();
        if (wait_elapsed >= wait_time) {
            // 自动切换到 GRASP_PLACE_STATE
            TransitionToState(GRASP_PLACE_STATE);
        }
    }
}
```

### 6.3 ExecuteGraspPlaceState

```cpp
void ExecuteGraspPlaceState() {
    if (gp_sub_state_ == GP_TRANSITION) {
        // 2秒插值到 Ready Pose
        const double duration = 2.0;
        double elapsed = (this->now() - gp_transition_start_time_).seconds();
        double t = std::clamp(elapsed / duration, 0.0, 1.0);
        
        for (int i = 0; i < G1_NUM_MOTOR; ++i) {
            q_ref_[i] = transition_start_positions_[i] 
                      + (locked_positions_[i] - transition_start_positions_[i]) * t;
        }
        
        // HC模式: 非手臂关节跟随实际值
        if (control_mode_ == HC_MODE) {
            auto motor_state = motor_state_buffer_.GetData();
            if (motor_state) {
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    if (!IsArmJoint(i)) {
                        q_ref_[i] = motor_state->q_meas[i];
                        locked_positions_[i] = motor_state->q_meas[i];
                    }
                }
            }
        }
        
        if (t >= 1.0) {
            gp_sub_state_ = GP_HOLD;
        }
        
    } else if (gp_sub_state_ == GP_HOLD) {
        // 保持 locked_positions_
        q_ref_ = locked_positions_;
        
        // HC模式: 非手臂关节持续跟随
        if (control_mode_ == HC_MODE) {
            auto motor_state = motor_state_buffer_.GetData();
            if (motor_state) {
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    if (!IsArmJoint(i)) {
                        locked_positions_[i] = motor_state->q_meas[i];
                    }
                }
            }
        }
        
    } else if (gp_sub_state_ == GP_PLANEXE) {
        // 执行轨迹
        ExecuteTrajectories();
    }
}
```

---

## 7. 轨迹执行详解

### 7.1 轨迹插值函数

```cpp
bool InterpolateTrajectory(
    const trajectory_msgs::msg::JointTrajectory& trajectory,
    const rclcpp::Time& start_time,
    const rclcpp::Time& current_time,
    std::array<float, G1_NUM_MOTOR>& q_ref)
{
    if (trajectory.points.empty()) return true;
    
    double elapsed = (current_time - start_time).seconds();
    
    // 1. 找到目标点
    size_t target_idx = 0;
    bool found = false;
    for (size_t i = 0; i < trajectory.points.size(); ++i) {
        double point_time = trajectory.points[i].time_from_start.sec 
                          + trajectory.points[i].time_from_start.nanosec * 1e-9;
        if (point_time >= elapsed) {
            target_idx = i;
            found = true;
            break;
        }
    }
    
    // 2. 轨迹完成
    if (!found) {
        const auto& last_point = trajectory.points.back();
        for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
            int motor_idx = joint_to_motor_map_[trajectory.joint_names[i]];
            q_ref[motor_idx] = last_point.positions[i];
        }
        return true;  // 完成
    }
    
    // 3. 线性插值
    if (target_idx == 0) {
        // 第一段: locked_positions_ → points[0]
        double t_end = trajectory.points[0].time_from_start.sec 
                     + trajectory.points[0].time_from_start.nanosec * 1e-9;
        if (t_end < 1e-6) {
            // t=0 直接赋值
            for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
                int motor_idx = joint_to_motor_map_[trajectory.joint_names[i]];
                q_ref[motor_idx] = trajectory.points[0].positions[i];
            }
        } else {
            double alpha = elapsed / t_end;
            for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
                int motor_idx = joint_to_motor_map_[trajectory.joint_names[i]];
                float q_start = locked_positions_[motor_idx];
                float q_end = trajectory.points[0].positions[i];
                q_ref[motor_idx] = q_start * (1.0f - alpha) + q_end * alpha;
            }
        }
    } else {
        // 中间段: points[idx-1] → points[idx]
        double t_start = trajectory.points[target_idx-1].time_from_start.sec 
                       + trajectory.points[target_idx-1].time_from_start.nanosec * 1e-9;
        double t_end = trajectory.points[target_idx].time_from_start.sec 
                     + trajectory.points[target_idx].time_from_start.nanosec * 1e-9;
        
        double duration = t_end - t_start;
        double alpha = (duration > 1e-6) ? (elapsed - t_start) / duration : 1.0;
        
        for (size_t i = 0; i < trajectory.joint_names.size(); ++i) {
            int motor_idx = joint_to_motor_map_[trajectory.joint_names[i]];
            float q_start = trajectory.points[target_idx-1].positions[i];
            float q_end = trajectory.points[target_idx].positions[i];
            q_ref[motor_idx] = q_start * (1.0f - alpha) + q_end * alpha;
        }
    }
    
    return false;  // 未完成
}
```

### 7.2 GP_PLANEXE 轨迹执行

```cpp
// 在 ExecuteGraspPlaceState() 的 GP_PLANEXE 分支中

// 左臂执行
if (left_trajectory_executing_) {
    if (InterpolateTrajectory(left_trajectory_, left_trajectory_start_time_, 
                              this->now(), q_ref_)) {
        // 轨迹完成
        left_trajectory_executing_ = false;
        
        auto result = std::make_shared<LeftArmAction::Result>();
        result->execute_status.success = true;
        result->execute_status.info = "Trajectory completed successfully";
        result->execute_status.retryable = "none";  // C1: 成功时 retryable = "none"
        result->execute_status.arm_states = BuildArmStates();  // C2: 填充 arm_states
        left_goal_handle_->succeed(result);
        
        // 更新 LP 为轨迹终点
        for (const auto& joint_name : left_trajectory_.joint_names) {
            int motor_idx = joint_to_motor_map_[joint_name];
            locked_positions_[motor_idx] = q_ref_[motor_idx];
        }
        
        last_trajectory_end_time_ = this->now();
    } else {
        // 发送 Feedback
        auto feedback = std::make_shared<LeftArmAction::Feedback>();
        feedback->traj_status = BuildTrajStatus(left_trajectory_, left_trajectory_start_time_);
        left_goal_handle_->publish_feedback(feedback);
        
        // 检查路径偏差
        if (CheckReplanRequired()) {
            left_trajectory_executing_ = false;
            auto result = std::make_shared<LeftArmAction::Result>();
            result->execute_status.success = false;
            result->execute_status.info = "PATH_TOLERANCE_VIOLATED";
            result->execute_status.retryable = "retryable";
            result->execute_status.arm_states = BuildArmStates();
            left_goal_handle_->abort(result);
        }
    }
}

// 右臂执行 (类似)
// 双臂执行 (同时插值左右臂)
```

---

## 8. Action Server 接口

### 8.1 LeftArm Action

```cpp
// Goal 处理
rclcpp_action::GoalResponse HandleLeftGoal(uuid, goal) {
    // 检查1: 必须在 GRASP_PLACE_STATE
    if (robot_state_ != GRASP_PLACE_STATE) {
        return REJECT;
    }
    
    // 检查2: 不能在 GP_TRANSITION
    if (gp_sub_state_ == GP_TRANSITION) {
        return REJECT;
    }
    
    // 检查3: 双臂正在执行时拒绝单臂
    if (dual_arm_trajectory_executing_) {
        return REJECT;
    }
    
    return ACCEPT_AND_EXECUTE;
}

// Cancel 处理
rclcpp_action::CancelResponse HandleLeftCancel(goal_handle) {
    left_trajectory_executing_ = false;
    
    // 更新 LP 为当前实际位置
    auto motor_state = motor_state_buffer_.GetData();
    for (const auto& joint_name : left_trajectory_.joint_names) {
        int motor_idx = joint_to_motor_map_[joint_name];
        locked_positions_[motor_idx] = motor_state->q_meas[motor_idx];
    }
    
    return ACCEPT;
}

// Accepted 处理
void HandleLeftAccepted(goal_handle) {
    left_goal_handle_ = goal_handle;
    auto goal = goal_handle->get_goal();
    
    // 保存 action_info / action_comp
    left_action_info_ = goal->action_info;
    left_action_comp_ = goal->action_comp;
    
    // 转换 TrajData → JointTrajectory
    left_trajectory_ = ConvertTrajData(goal->traj_data);
    
    // 验证关节名称
    for (const auto& joint_name : left_trajectory_.joint_names) {
        if (!joint_to_motor_map_.count(joint_name)) {
            // 关节名不存在，abort
            auto result = std::make_shared<LeftArmAction::Result>();
            result->execute_status.success = false;
            result->execute_status.info = "INVALID_JOINTS";
            goal_handle->abort(result);
            return;
        }
    }
    
    // 开始执行
    left_trajectory_executing_ = true;
    left_trajectory_start_time_ = this->now();
    gp_sub_state_ = GP_PLANEXE;
}
```

### 8.2 RightArm Action (类似 LeftArm)

### 8.3 DualArm Action

```cpp
// Goal 处理
rclcpp_action::GoalResponse HandleDualArmGoal(uuid, goal) {
    if (robot_state_ != GRASP_PLACE_STATE) return REJECT;
    if (gp_sub_state_ == GP_TRANSITION) return REJECT;
    
    // 检查: 单臂正在执行时拒绝双臂
    if (left_trajectory_executing_ || right_trajectory_executing_) {
        return REJECT;
    }
    
    return ACCEPT_AND_EXECUTE;
}

// Accepted 处理
void HandleDualArmAccepted(goal_handle) {
    dual_arm_goal_handle_ = goal_handle;
    auto goal = goal_handle->get_goal();
    
    dual_arm_action_info_ = goal->action_info;
    dual_arm_action_comp_ = goal->action_comp;
    
    // 转换左右臂轨迹
    dual_arm_left_trajectory_ = ConvertTrajData(goal->traj_data_left);
    dual_arm_right_trajectory_ = ConvertTrajData(goal->traj_data_right);
    
    // 验证关节名称...
    
    dual_arm_trajectory_executing_ = true;
    dual_arm_trajectory_start_time_ = this->now();
    gp_sub_state_ = GP_PLANEXE;
}
```

---

## 9. 底层指令发布

### 9.1 LowCommandPublisher (LC: 2ms / HC: 20ms)

```cpp
void LowCommandPublisher() {
    // 更新权重渐变
    if (hc_weight_transitioning_) {
        UpdateHcWeight();
    }
    
    auto motor_cmd = motor_command_buffer_.GetData();
    if (!motor_cmd) return;
    
    unitree_hg::msg::LowCmd cmd;
    
    if (control_mode_ == HC_MODE) {
        BuildHcUpperCommand(cmd, *motor_cmd);
    } else {
        BuildLcFullBodyCommand(cmd, *motor_cmd);
        GetCrc(cmd);
    }
    
    lowcmd_publisher_->publish(cmd);
}
```

### 9.2 BuildHcUpperCommand (HC模式)

```cpp
void BuildHcUpperCommand(unitree_hg::msg::LowCmd& cmd, const MotorCommand& mc) {
    // 仅填充双臂关节 (不设置 mode, mode_pr, mode_machine)
    for (int idx : HC_ARM_JOINTS) {
        cmd.motor_cmd[idx].q = mc.q_target[idx];
        cmd.motor_cmd[idx].dq = mc.dq_target[idx];
        cmd.motor_cmd[idx].kp = mc.kp[idx];
        cmd.motor_cmd[idx].kd = mc.kd[idx];
        cmd.motor_cmd[idx].tau = mc.tau_ff[idx];
    }
    
    // 腰部关节设置阻尼
    for (int idx : WAIST_JOINTS) {
        cmd.motor_cmd[idx].q = 0.0f;
        cmd.motor_cmd[idx].dq = 0.0f;
        cmd.motor_cmd[idx].kp = 0.0f;
        cmd.motor_cmd[idx].kd = 6.0f;
        cmd.motor_cmd[idx].tau = 0.0f;
    }
    
    // 权重门控
    cmd.motor_cmd[WEIGHT_GATE_INDEX].q = hc_weight_;
}
```

### 9.3 BuildLcFullBodyCommand (LC模式)

```cpp
void BuildLcFullBodyCommand(unitree_hg::msg::LowCmd& cmd, const MotorCommand& mc) {
    cmd.mode_pr = 0;
    cmd.mode_machine = mode_machine_;
    
    // 全身29个关节
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        cmd.motor_cmd[i].mode = 0x01;  // Servo mode
        cmd.motor_cmd[i].q = mc.q_target[i];
        cmd.motor_cmd[i].dq = mc.dq_target[i];
        cmd.motor_cmd[i].kp = mc.kp[i];
        cmd.motor_cmd[i].kd = mc.kd[i];
        cmd.motor_cmd[i].tau = mc.tau_ff[i];
    }
}
```

---

## 10. 服务接口

### 10.1 Back2HomeState 服务

```cpp
void Back2HomeStateCallback(request, response) {
    if (robot_state_ == HOME_STATE) {
        // 已在 HOME_STATE，重置状态机
        home_transition_started_ = false;
        home_reached_ = false;
        response->success = true;
        response->message = "Already in HOME_STATE, restarting transition";
        return;
    }
    
    TransitionToState(HOME_STATE);
    response->success = true;
    response->message = "Transitioning to HOME_STATE";
}
```

### 10.2 Back2GPState 服务

```cpp
void Back2GPStateCallback(request, response) {
    if (robot_state_ == GRASP_PLACE_STATE) {
        // 已在 GP_STATE，强制触发 Transition 回到 Ready Pose
        gp_sub_state_ = GP_TRANSITION;
        gp_transition_start_time_ = this->now();
        
        auto motor_state = motor_state_buffer_.GetData();
        transition_start_positions_ = motor_state->q_meas;
        
        // 重置目标为 Ready Pose
        if (control_mode_ == HC_MODE) {
            for (int idx : HC_ARM_JOINTS) {
                locked_positions_[idx] = grasp_place_positions_[idx];
            }
        } else {
            locked_positions_ = grasp_place_positions_;
        }
    } else {
        TransitionToState(GRASP_PLACE_STATE);
    }
    
    response->success = true;
    response->message = "Transitioning to GRASP_PLACE_STATE (Ready Pose)";
}
```

---

## 11. 工具函数

### 11.1 BuildArmStates (C2 新增)

```cpp
g1_interfaces::msg::ArmStates BuildArmStates() const {
    g1_interfaces::msg::ArmStates msg;
    msg.header.stamp = this->now();
    
    // arm_model
    if (robot_state_ != GRASP_PLACE_STATE) {
        msg.arm_model = "HOME_STATE";
    } else if (gp_sub_state_ == GP_TRANSITION) {
        msg.arm_model = "GP_TRANSITION";
    } else if (gp_sub_state_ == GP_PLANEXE) {
        msg.arm_model = "GP_EXECUTE";
    } else {
        msg.arm_model = "GP_HOLD";
    }
    
    // arm_status
    msg.arm_status.left = IsLeftArmBusy() ? "Busy" : "Ready";
    msg.arm_status.right = IsRightArmBusy() ? "Busy" : "Ready";
    
    return msg;
}
```

### 11.2 Busy 检查函数

```cpp
bool IsLeftArmBusy() const {
    if (gp_sub_state_ == GP_TRANSITION) return true;
    if (gp_sub_state_ == GP_PLANEXE && 
        (left_trajectory_executing_ || dual_arm_trajectory_executing_)) {
        return true;
    }
    return false;
}

bool IsRightArmBusy() const {
    if (gp_sub_state_ == GP_TRANSITION) return true;
    if (gp_sub_state_ == GP_PLANEXE && 
        (right_trajectory_executing_ || dual_arm_trajectory_executing_)) {
        return true;
    }
    return false;
}
```

### 11.3 CheckReplanRequired

```cpp
bool CheckReplanRequired() {
    auto motor_state = motor_state_buffer_.GetData();
    if (!motor_state) return false;
    
    const float error_threshold = 0.052f;  // 3度
    
    for (int idx : HC_ARM_JOINTS) {
        float error = std::abs(motor_state->q_meas[idx] - q_ref_[idx]);
        if (error > error_threshold) {
            return true;  // 需要重规划
        }
    }
    
    return false;
}
```

### 11.4 ConvertTrajData

```cpp
trajectory_msgs::msg::JointTrajectory ConvertTrajData(
    const g1_interfaces::msg::TrajData& traj_data) 
{
    trajectory_msgs::msg::JointTrajectory traj;
    traj.joint_names = traj_data.joint_names;
    
    for (const auto& pt : traj_data.points) {
        trajectory_msgs::msg::JointTrajectoryPoint point;
        point.positions = pt.positions;
        point.velocities = pt.velocities;
        point.accelerations = pt.accelerations;
        point.time_from_start = pt.time_from_start;
        traj.points.push_back(point);
    }
    
    return traj;
}
```

---

## 12. 通信接口总览

### 12.1 Action Servers (接收 Executor 轨迹)

| Action 名称 | 类型 | 描述 |
|------------|------|------|
| `/left_arm_controller/execute` | LeftArmAction | 左臂轨迹执行 |
| `/right_arm_controller/execute` | RightArmAction | 右臂轨迹执行 |
| `/dual_arm_controller/execute` | DualArmAction | 双臂轨迹执行 |

### 12.2 Services

| Service 名称 | 类型 | 描述 |
|-------------|------|------|
| `back_to_home_state` | g1_interfaces/srv/Back2HomeState | 切换到 HOME_STATE |
| `back_to_gp_state` | g1_interfaces/srv/Back2GPState | 切换到 GP_STATE |

### 12.3 Topics

| Topic 名称 | 类型 | 方向 | 频率 | 描述 |
|-----------|------|------|------|------|
| `/lowcmd` | unitree_hg/LowCmd | Pub | LC: 500Hz | LC模式指令 |
| `/arm_sdk` | unitree_hg/LowCmd | Pub | HC: 50Hz | HC模式指令 |
| `/lowstate` | unitree_hg/LowState | Sub | - | 机器人状态 |
| `/joint_states` | sensor_msgs/JointState | Pub | 50Hz | 关节状态 |
| `/locked_joint_states` | sensor_msgs/JointState | Pub | 20Hz | LP 发布 |
| `arm_states` | g1_interfaces/ArmStates | Pub | 20Hz | 手臂状态 |

### 12.4 Debug Topics

| Topic 名称 | 描述 |
|-----------|------|
| `/g1_debug/transition_start` | 过渡起始位置 |
| `/g1_debug/q_ref` | 当前参考位置 |
| `/g1_debug/final_cmd` | 最终发送指令 |

---

## 13. 初始化流程

### 13.1 InitializationThread

```cpp
void InitializationThread() {
    std::this_thread::sleep_for(5s);
    
    // 1. 获取当前电机状态
    auto motor_state = motor_state_buffer_.GetData();
    while (!motor_state && retries < 50) {
        std::this_thread::sleep_for(100ms);
        motor_state = motor_state_buffer_.GetData();
        retries++;
    }
    
    // 2. 保存初始位置
    initial_arm_positions_ = motor_state->q_meas;
    
    if (control_mode_ == LC_MODE) {
        // LC模式: 释放高级控制
        motion_switch_client_->ReleaseMode();
        
        locked_positions_ = home_mode_positions_;
        q_ref_ = locked_positions_;
        robot_state_ = HOME_STATE;
        state_initialized_ = true;
        
    } else if (control_mode_ == HC_MODE) {
        // HC模式: 权重渐变 0→1
        for (int step = 0; step <= weight_steps; ++step) {
            hc_weight_ = static_cast<float>(step) / weight_steps;
            
            // 发送 initial_arm_positions_ + weight
            unitree_hg::msg::LowCmd low_cmd;
            for (int idx : HC_ARM_JOINTS) {
                low_cmd.motor_cmd[idx].q = initial_arm_positions_[idx];
                low_cmd.motor_cmd[idx].kp = 60.0f;
                low_cmd.motor_cmd[idx].kd = 1.5f;
            }
            low_cmd.motor_cmd[WEIGHT_GATE_INDEX].q = hc_weight_;
            lowcmd_publisher_->publish(low_cmd);
            
            std::this_thread::sleep_for(2ms);
        }
        
        // 设置目标姿态并开始 GP_TRANSITION
        for (int idx : HC_ARM_JOINTS) {
            locked_positions_[idx] = grasp_place_positions_[idx];
        }
        
        robot_state_ = GRASP_PLACE_STATE;
        gp_sub_state_ = GP_TRANSITION;
        gp_transition_start_time_ = this->now();
        state_initialized_ = true;
    }
}
```

---

## 14. 完整数据流图

```mermaid
flowchart TB
    subgraph ExecutorLayer["Executor Layer"]
        Exec[G1MotionExecutor]
    end
    
    subgraph ControlrosLayer["Controlros Layer"]
        subgraph ActionServers["Action Servers"]
            LAS[LeftArm Server]
            RAS[RightArm Server]
            DAS[DualArm Server]
        end
        
        subgraph StateMachine["State Machine"]
            SM[RobotState]
            SUB[GraspPlaceSubState]
        end
        
        subgraph ControlLoop["Control Loop (2ms)"]
            TC[TrajectoryControl]
            EHS[ExecuteHomeState]
            EGPS[ExecuteGraspPlaceState]
            IT[InterpolateTrajectory]
        end
        
        subgraph DataBuffers["Data Buffers"]
            MSB[motor_state_buffer_]
            MCB[motor_command_buffer_]
        end
        
        subgraph Publishers["Publishers"]
            LCP[LowCommandPublisher]
            JSP[PublishJointStates]
            ASP[PublishArmStates]
        end
        
        subgraph Services["Services"]
            B2H[Back2HomeState]
            B2G[Back2GPState]
        end
    end
    
    subgraph HardwareLayer["Hardware Layer"]
        Robot[G1 Robot]
    end
    
    %% Executor → Controlros
    Exec -->|LeftArmAction| LAS
    Exec -->|RightArmAction| RAS
    Exec -->|DualArmAction| DAS
    
    %% Action Servers → State Machine
    LAS --> SUB
    RAS --> SUB
    DAS --> SUB
    
    %% State Machine → Control Loop
    SM --> TC
    SUB --> TC
    TC --> EHS
    TC --> EGPS
    EGPS --> IT
    
    %% Control Loop → Data Buffers
    TC --> MCB
    
    %% Publishers
    MCB --> LCP
    LCP -->|/lowcmd or /arm_sdk| Robot
    Robot -->|/lowstate| MSB
    MSB --> JSP
    MSB --> TC
    JSP -->|/joint_states| Exec
    ASP -->|arm_states| Exec
    
    %% Services
    B2H --> SM
    B2G --> SM
```

---

## 15. 配置文件 (g1_joint_config.yaml)

```yaml
home_mode:
  joints:
    motor_0_left_hip_pitch: 0.0
    motor_1_left_hip_roll: 0.0
    # ... (全部29个关节)
    motor_15_left_shoulder_pitch: 0.0
    motor_16_left_shoulder_roll: 0.0
    # ...

GP_State_LC:
  joints:
    motor_0_left_hip_pitch: 0.0
    # ... (全部29个关节, LC模式用)

GP_State_HC:
  joints:
    motor_15_left_shoulder_pitch: 0.3
    motor_16_left_shoulder_roll: 0.2
    # ... (仅14个双臂关节, HC模式用)
```

---

## 16. 错误处理规则

### 16.1 retryable 字段规则 (C1 修复后)

| 情况 | retryable 值 | 描述 |
|------|-------------|------|
| 成功 | `"none"` | 轨迹执行成功 |
| PATH_TOLERANCE_VIOLATED | `"retryable"` | 路径偏差过大 |
| INVALID_JOINTS | - | 关节名无效 (abort) |

### 16.2 arm_states 规则 (C2 修复后)

- 所有 Result 消息必须包含 `arm_states` 字段
- 调用 `BuildArmStates()` 获取当前状态

---

## 17. 文档版本历史

| 版本 | 日期 | 修改内容 |
|-----|------|---------|
| V2.3-Complete | 2026-01-31 | 完整版数据流文档 |
| - | - | 包含状态机详解 |
| - | - | 包含控制循环实现 |
| - | - | 包含轨迹插值算法 |
| - | - | 包含 Action Server 接口 |
| - | - | 包含 C1/C2 修复 (retryable/arm_states) |
| - | - | 包含 BuildArmStates() 函数 |
