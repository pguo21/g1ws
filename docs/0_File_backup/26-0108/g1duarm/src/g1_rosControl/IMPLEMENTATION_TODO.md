# G1 四状态机控制器重构 - 实现待办清单

## ✅ 已完成部分

1. **YAML配置文件生成** ✅
   - 路径: `/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_rosControl/config/g1_joint_config.yaml`
   - 包含 `home_mode` (站立姿态) 和 `pre_grasp_mode` (预抓取姿态)

2. **状态枚举定义** ✅
   - `RobotControlState`: HOME_MODE, PRE_GRASP_MODE, PLAN_MODE, LOCK_MODE

3. **类成员变量更新** ✅
   - 添加 YAML配置数组: `home_mode_positions_`, `pre_grasp_mode_positions_`
   - 添加状态变量: `robot_state_`, `state_initialized_`
   - 添加LOCK_MODE计时器: `lock_timer_active_`, `user_requested_continue_lock_`

4. **新函数添加** ✅
   - `LoadJointConfig()`: 加载YAML配置
   - `continueLockService()`: 处理10秒询问服务
   - `StartTransitionTo()`: 生成平滑状态转换轨迹

5. **LowStateHandler重写** ✅
   - 简化为首次初始化时启动HOME_MODE

6. **服务更新** ✅
   - 删除 `home_arms_service_`
   - 添加 `continue_lock_service_` (`/continue_lock`)

## ⚠️ 未完成部分（需要继续）

### 1. **TrajectoryControl() 核心逻辑** - 🔴 关键

当前状态：已修改开头部分，但主体逻辑仍是旧的dual-arm代码

需要实现的完整逻辑：

```cpp
void TrajectoryControl() {
    MotorCommand motor_command_tmp;
    const std::shared_ptr<const MotorState> ms = motor_state_buffer_.GetData();
    if (!ms || !state_initialized_) return;
    
    // 初始化所有电机控制参数
    for (int i = 0; i < G1_NUM_MOTOR; ++i) {
        motor_command_tmp.kp.at(i) = GetMotorKp(G1MotorType[i]);
        motor_command_tmp.kd.at(i) = GetMotorKd(G1MotorType[i]);
        motor_command_tmp.dq_target.at(i) = 0.0;
        motor_command_tmp.tau_ff.at(i) = 0.0;
        motor_command_tmp.q_target.at(i) = ms->q.at(i);  // 默认保持当前位置
    }
    
    // === 状态机处理 ===
    switch (robot_state_) {
        case HOME_MODE:
        case PRE_GRASP_MODE:
            // 检查状态转换轨迹是否执行中
            if (trajectory_active_) {
                ExecuteStateTransitionTrajectory(motor_command_tmp);
                // 检查是否完成
                if (IsTrajectoryCompleted()) {
                    OnStateTransitionCompleted();
                }
            } else {
                // 已完成转换，锁定在目标位置
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    motor_command_tmp.q_target.at(i) = locked_positions_[i];
                }
            }
            break;
            
        case PLAN_MODE:
            // MoveIt控制双臂
            if (left_trajectory_executing_ || right_trajectory_executing_) {
                ExecuteMoveItTrajectories(motor_command_tmp);
                // 检查双臂是否都完成
                if (!left_trajectory_executing_ && !right_trajectory_executing_) {
                    TransitionToLockMode();
                }
            } else {
                // 无轨迹时保持锁定
                for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                    motor_command_tmp.q_target.at(i) = locked_positions_[i];
                }
            }
            break;
            
        case LOCK_MODE:
            // 所有关节锁定
            for (int i = 0; i < G1_NUM_MOTOR; ++i) {
                motor_command_tmp.q_target.at(i) = locked_positions_[i];
            }
            
            // 超时管理
            if (lock_timer_active_) {
                double elapsed = (this->get_clock()->now() - lock_timer_start_time_).seconds();
                
                if (elapsed >= LOCK_FIRST_ASK_TIME && !user_requested_continue_lock_) {
                    // 10秒时询问
                    RCLCPP_WARN(this->get_logger(), "⏰ [LOCK_MODE] 已锁定10秒，调用服务: ros2 service call /continue_lock std_srvs/srv/Trigger");
                    // 注意：实际询问需要外部调用服务
                }
                
                if (elapsed >= LOCK_TIMEOUT_DURATION) {
                    // 20秒超时检查
                    if (user_requested_continue_lock_) {
                        // 用户请求继续 → 重置计时器
                        RCLCPP_INFO(this->get_logger(), "🔒 [LOCK_MODE] 用户确认，继续锁定20秒");
                        lock_timer_start_time_ = this->get_clock()->now();
                        user_requested_continue_lock_ = false;
                    } else if (left_trajectory_executing_ || right_trajectory_executing_) {
                        // 有新MoveIt轨迹 → 进入PLAN_MODE
                        RCLCPP_INFO(this->get_logger(), "🎯 [LOCK_MODE → PLAN_MODE] 收到新轨迹");
                        robot_state_ = PLAN_MODE;
                        lock_timer_active_ = false;
                    } else {
                        // 什么都没有 → 返回PRE_GRASP_MODE
                        RCLCPP_INFO(this->get_logger(), "⏰ [LOCK_MODE → PRE_GRASP_MODE] 超时归零");
                        lock_timer_active_ = false;
                        robot_state_ = PRE_GRASP_MODE;
                        StartTransitionTo(PRE_GRASP_MODE);
                    }
                }
            }
            break;
    }
    
    // 写入命令缓冲区
    motor_command_buffer_.SetData(motor_command_tmp);
}
```

**所需辅助函数：**
- `ExecuteStateTransitionTrajectory()`: 执行HOME/PRE_GRASP轨迹插值
- `IsTrajectoryCompleted()`: 检查轨迹是否完成
- `OnStateTransitionCompleted()`: 处理状态转换完成（HOME→PRE_GRASP→PRE_GRASP保持）
- `ExecuteMoveItTrajectories()`: 执行双臂MoveIt轨迹（保留旧代码逻辑）
- `TransitionToLockMode()`: 从PLAN_MODE进入LOCK_MODE

### 2. **MoveIt Action Server 回调修改** - 🟡 中等优先级

当前: `handle_left_accepted()` 和 `handle_right_accepted()` 设置 `arm_state_ = MOVEIT`

需要修改为:
```cpp
void handle_left_accepted(...) {
    // 如果在PRE_GRASP_MODE → 转换到PLAN_MODE
    if (robot_state_ == PRE_GRASP_MODE) {
        RCLCPP_INFO(this->get_logger(), "[PRE_GRASP_MODE → PLAN_MODE] 收到LEFT ARM轨迹");
        robot_state_ = PLAN_MODE;
    }
    
    left_trajectory_executing_ = true;
    left_trajectory_ = goal->trajectory;
    left_trajectory_start_time_ = this->get_clock()->now();
    left_goal_handle_ = goal_handle;
}
```

### 3. **PublishJointStates() 修改** - 🟢 低优先级

当前代码包含旧的 `legs_waist_locked_` 逻辑，需要简化：
- 所有腿部+腰部关节：直接发布当前状态（或锁定值）
- 手臂关节：根据状态机状态发布

### 4. **删除废弃代码** - 🟢 低优先级

搜索并删除以下废弃变量和代码：
- `legs_waist_locked_`
- `arm_state_`
- `arms_home_positions_`
- `home_trajectory_active_`
- `home_trajectory_`
- `locked_state_timer_active_`
- `LOCKED_STATE_DURATION`

### 5. **编译测试** - 🔴 关键

```bash
cd ~/g1ws/unitree_ros2/g1duarm
source ~/g1ws/unitree_ros2/setup.sh
colcon build --packages-select g1_rosControl
```

**预期编译错误：**
- `StartArmsHoming()` 未定义（已删除）
- `MOVEIT` 枚举未定义（已删除）
- 其他旧变量引用

### 6. **功能测试流程** - 🔴 关键

```bash
# 终端1: 启动控制节点
source ~/g1ws/unitree_ros2/g1duarm/install/setup.bash
ros2 run g1_rosControl demo_pure_bridge

# 终端2: 监控状态
ros2 topic echo /joint_states

# 终端3: 10秒后测试询问服务
ros2 service call /continue_lock std_srvs/srv/Trigger

# 终端4: 测试MoveIt轨迹（需要MoveIt节点）
# 发送轨迹后观察 PRE_GRASP → PLAN → LOCK → PRE_GRASP 循环
```

## 📋 实现顺序建议

1. **首先**: 完成 `TrajectoryControl()` 核心逻辑（最重要）
2. **然后**: 修改 MoveIt Action Server 回调
3. **接着**: 清理废弃代码
4. **最后**: 编译测试并修复错误

## 🔧 快速参考

### 状态转换流程
```
节点启动
  ↓
HOME_MODE (站立姿态, 3秒) 
  ↓ 自动
PRE_GRASP_MODE (预抓取, 3秒) 
  ↓ 完成后保持
PRE_GRASP_MODE (锁定，等待MoveIt)
  ↓ 收到MoveIt轨迹
PLAN_MODE (执行轨迹)
  ↓ 轨迹完成
LOCK_MODE (锁定20秒)
  ├─ T=10s: 询问是否继续
  ├─ T=20s 有输入"yes" → 继续LOCK_MODE (重置计时器)
  ├─ T=20s 有新MoveIt → PLAN_MODE
  └─ T=20s 无输入 → PRE_GRASP_MODE
```

### 关键常量
- `LOCK_FIRST_ASK_TIME` = 10.0秒
- `LOCK_TIMEOUT_DURATION` = 20.0秒
- 状态转换轨迹时长 = 3.0秒

### YAML配置路径
```cpp
config_file_path_ = "/home/ntu/g1ws/unitree_ros2/g1duarm/src/g1_rosControl/config/g1_joint_config.yaml"
```

### 服务接口
- `/continue_lock` (std_srvs/srv/Trigger): 回应10秒询问

---

**最后更新**: 2025-12-02
**状态**: 框架已搭建，核心TrajectoryControl逻辑待实现
