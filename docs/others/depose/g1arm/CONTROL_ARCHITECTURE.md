# G1 机器人控制架构文档

## 📋 概述

本文档说明 G1 双臂机器人从物理硬件到 MoveIt2 的完整控制流程，包括 ros2_control 集成和节点通信。

---

## 🏗️ 系统架构图

```
┌─────────────────────────────────────────────────────────────────┐
│                    G1 物理机器人硬件                               │
│  (29 个电机: 12 腿 + 3 腰 + 14 臂)                                │
└──────────────────┬──────────────────────────────────────────────┘
                   │ UDP/DDS (1000 Hz)
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│              Unitree SDK (unitree_sdk2_python)                  │
│  - 发布: /lowstate (LowState msg, 包含所有电机状态)                │
│  - 订阅: /arm_sdk (LowCmd msg, 接收控制命令)                       │
└──────────────────┬──────────────────────────────────────────────┘
                   │
                   │ /lowstate (BestEffort QoS)
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│          G1ArmSDK (ros2_control 硬件接口)                        │
│  位置: g1_control_cpp/src/g1_arm_sdk.cpp                        │
│                                                                  │
│  功能:                                                           │
│  1. 订阅 /lowstate → 提取 14 个手臂关节状态                       │
│  2. 提供 state_interfaces (position, velocity)                  │
│  3. 接收 command_interfaces (position)                          │
│  4. 发布 /arm_sdk → 控制 G1 手臂电机                             │
│                                                                  │
│  安全机制:                                                        │
│  - clip_q_target(): 速度限制 (20 rad/s)                         │
│  - arm_sdk_weight: 平滑权重切换 (0→1, 1秒)                      │
│  - PD 控制: kp=60, kd=1.5                                       │
└──────────────────┬──────────────────────────────────────────────┘
                   │
                   │ ros2_control interfaces
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│           controller_manager (ROS2 控制器管理器)                  │
│                                                                  │
│  加载的控制器:                                                    │
│  1. joint_state_broadcaster                                     │
│     - 输入: state_interfaces (14 joints)                        │
│     - 输出: /joint_states                                       │
│                                                                  │
│  2. dual_arm_controller (JointTrajectoryController)             │
│     - 输入: /dual_arm_controller/joint_trajectory               │
│     - 输出: command_interfaces (14 joints)                      │
│     - 配置: ros2_controllers.yaml                                │
└──────────────────┬──────────────────────────────────────────────┘
                   │
                   │ /joint_states (200 Hz)
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│             robot_state_publisher                               │
│  - 订阅: /joint_states                                          │
│  - 发布: /tf, /tf_static (机器人坐标系变换)                       │
│  - 使用: g1.urdf.xacro (机器人描述)                              │
└──────────────────┬──────────────────────────────────────────────┘
                   │
                   │ /tf + URDF
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│                   MoveIt2 Move Group                             │
│  位置: moveit_ros_move_group                                     │
│                                                                  │
│  功能:                                                           │
│  1. 运动规划 (OMPL)                                             │
│  2. 逆运动学 (KDL)                                              │
│  3. 碰撞检测                                                     │
│  4. 轨迹执行                                                     │
│                                                                  │
│  规划组:                                                         │
│  - left_arm: 7-DOF (肩3+肘1+腕3)                               │
│  - right_arm: 7-DOF                                             │
│  - dual_arm: 14-DOF (两臂同时控制)                              │
│                                                                  │
│  接口:                                                           │
│  - Action: /move_action (MoveGroup.action)                      │
│  - Topic: /display_planned_path                                 │
└──────────────────┬──────────────────────────────────────────────┘
                   │
                   │ /dual_arm_controller/follow_joint_trajectory
                   ▼
┌─────────────────────────────────────────────────────────────────┐
│              JointTrajectoryController                           │
│  - 接收: MoveIt2 规划的轨迹                                      │
│  - 插值: 生成平滑的关节位置命令                                   │
│  - 输出: command_interfaces → G1ArmSDK                          │
└─────────────────────────────────────────────────────────────────┘
```

---

## 🔄 控制流程详解

### 1. **从机器人硬件读取状态** (read cycle, 200 Hz)

```cpp
// G1ArmSDK::read()
1. 订阅 /lowstate (LowState msg) [来自 Unitree SDK]
   - 包含 35 个电机状态 (motor_state[0-34])
   - 关节编号映射:
     [0-11]  : 腿部关节 (不使用)
     [12-14] : 腰部关节 (暂时屏蔽)
     [15-21] : 左臂 7 关节
     [22-28] : 右臂 7 关节
     [29-34] : 保留/未使用

2. 提取手臂关节状态 (arm_joints[15-28])
   for (int j=0; j<14; j++) {
       hw_positions_[j] = msg.motor_state[arm_joints[j]].q;
       hw_velocities_[j] = msg.motor_state[arm_joints[j]].dq;
   }

3. 更新 state_interfaces
   - position: hw_positions_[0-13]
   - velocity: hw_velocities_[0-13]
```

### 2. **joint_state_broadcaster 发布关节状态**

```yaml
# 订阅: state_interfaces
# 发布: /joint_states (sensor_msgs/JointState)
header:
  stamp: <当前时间>
name:
  - left_shoulder_pitch_joint
  - left_shoulder_roll_joint
  - ...
  - right_wrist_yaw_joint
position: [14 个关节角度]
velocity: [14 个关节速度]
```

### 3. **MoveIt2 接收位姿目标并规划**

```python
# 用户输入或程序发送位姿目标
goal = MoveGroup.Goal()
goal.request.goal_constraints = [
    PositionConstraint(
        link_name="left_wrist_yaw_link",
        target_position=[x, y, z]
    ),
    OrientationConstraint(
        link_name="left_wrist_yaw_link",
        target_orientation=[qx, qy, qz, qw]
    )
]

# MoveIt2 内部流程:
1. 逆运动学 (IK) → 计算目标关节角度
2. OMPL 规划 → 生成无碰撞路径
3. 轨迹平滑 → 生成时间参数化轨迹
4. 发布到控制器 → /dual_arm_controller/follow_joint_trajectory
```

### 4. **dual_arm_controller 执行轨迹**

```yaml
# 接收轨迹 (trajectory_msgs/JointTrajectory)
points:
  - positions: [14 个关节目标]
    velocities: [14 个速度]
    time_from_start: 0.5s
  - positions: [下一个航点]
    time_from_start: 1.0s
  ...

# 控制器内部 (200 Hz):
1. 轨迹插值 → 计算当前时刻的目标位置
2. 更新 command_interfaces[0-13]
```

### 5. **向机器人硬件写入命令** (write cycle, 200 Hz)

```cpp
// G1ArmSDK::write()
for (int j=0; j<14; j++) {
    // 1. 安全速度限制
    double target_q = clip_q_target(hw_commands_[j], hw_positions_[j]);
    
    // 2. 构造电机命令
    low_cmd_msg_.motor_cmd[arm_joints[j]].mode = 1;  // 位置模式
    low_cmd_msg_.motor_cmd[arm_joints[j]].q = target_q;
    low_cmd_msg_.motor_cmd[arm_joints[j]].kp = 60.0;
    low_cmd_msg_.motor_cmd[arm_joints[j]].kd = 1.5;
}

// 3. 发布到机器人
arm_sdk_publisher_->publish(low_cmd_msg_);  // → /arm_sdk
```

---

## 📦 关键包和节点

### g1_control_cpp (C++)

| 文件 | 功能 |
|------|------|
| `g1_arm_sdk.cpp` | ros2_control 硬件接口插件 |
| `g1_arm_sdk.hpp` | 头文件，定义关节索引枚举 |
| `motor_crc_hg.cpp` | CRC 校验（Unitree 协议） |

**重要配置:**
- 控制频率: 200 Hz (`update_rate: 200` in ros2_controllers.yaml)
- 速度限制: 20 rad/s (`arm_velocity_limit_`)
- PD 增益: kp=60, kd=1.5
- 权重切换: 1 秒 (50 步 × 20ms)

### g1_control_py (Python)

| 文件 | 功能 | 用途 |
|------|------|------|
| `lowstate_translator.py` | LowState → JointState | ⚠️ **不应与 ros2_control 同时使用** |
| `dummy_joint_state.py` | 发布手部关节假数据 | 避免 TF 警告 |
| `interactive_pose_control.py` | 🆕 交互式位姿控制 | 手动输入目标位姿 |
| `goal_pose_republisher.py` | 转发 RViz 目标 | 可选 |

### g1_moveit_config

| 文件 | 功能 |
|------|------|
| `g1.urdf.xacro` | 机器人描述（URDF） |
| `g1.srdf` | MoveIt 语义描述 |
| `ros2_controllers.yaml` | ros2_control 配置 |
| `moveit_controllers.yaml` | MoveIt 控制器映射 |
| `g1_real_robot.launch.py` | 完整系统启动文件 |

---

## ⚙️ 配置文件分析

### ros2_controllers.yaml

```yaml
controller_manager:
  ros__parameters:
    update_rate: 200  # 控制循环频率

dual_arm_controller:
  ros__parameters:
    joints:
      # 14 个手臂关节（不包括腰部）
      - left_shoulder_pitch_joint
      - ...
      - right_wrist_yaw_joint
    
    command_interfaces: [position]
    state_interfaces: [position, velocity]
    
    constraints:
      goal_time: 0.5  # 到达目标的时间容差
      stopped_velocity_tolerance: 0.02  # 停止判定阈值
      
      # 每个关节的位置容差
      *_joint:
        trajectory: 0.05  # 轨迹跟踪容差 (rad)
        goal: 0.02        # 目标位置容差 (rad)
```

### g1.urdf.xacro 中的 ros2_control 定义

```xml
<ros2_control name="G1ArmSDK" type="system">
  <hardware>
    <plugin>g1_control_cpp/G1ArmSDK</plugin>
  </hardware>
  
  <!-- 14 个关节定义 -->
  <joint name="left_shoulder_pitch_joint">
    <command_interface name="position"/>
    <state_interface name="position"/>
    <state_interface name="velocity"/>
  </joint>
  ...
</ros2_control>
```

---

## 🚀 使用方法

### 1. 启动完整系统

```bash
# 终端 1: 启动 ros2_control + MoveIt2
cd ~/g1ws/unitree_ros2/g1arm
source install/setup.bash
ros2 launch g1_moveit_config g1_real_robot.launch.py use_rviz:=true
```

**启动顺序:**
1. robot_state_publisher
2. ros2_control_node (加载 G1ArmSDK 插件)
3. joint_state_broadcaster (延迟 2 秒)
4. dual_arm_controller (等待 broadcaster 成功)
5. move_group (MoveIt2)
6. rviz2

### 2. 检查系统状态

```bash
# 检查控制器
ros2 control list_controllers

# 应该显示:
# joint_state_broadcaster[joint_state_broadcaster/JointStateBroadcaster] active
# dual_arm_controller[joint_trajectory_controller/JointTrajectoryController] active

# 检查话题
ros2 topic list | grep -E "(joint_states|lowstate|arm_sdk)"
# /joint_states
# /lowstate
# /arm_sdk

# 检查关节状态频率
ros2 topic hz /joint_states
# average rate: 200.000
```

### 3. 使用交互式位姿控制

```bash
# 终端 2: 启动交互式控制节点
cd ~/g1ws/unitree_ros2/g1arm
source install/setup.bash
ros2 run g1_control_py interactive_pose_control
```

**命令示例:**
```
输入命令 > left 0.35 0.25 0.3
# 左臂移动到 (x=0.35, y=0.25, z=0.3)

输入命令 > right 0.35 -0.25 0.3 0 0.707 0 0.707
# 右臂移动并旋转 90 度

输入命令 > dual 0.3 0.2 0.3 0.3 -0.2 0.3
# 双臂同时移动

输入命令 > home
# 回到初始位置

输入命令 > quit
# 退出
```

---

## ⚠️ 重要注意事项

### 1. **不要同时运行 lowstate_translator**

```bash
# ❌ 错误: 会产生冲突
ros2 run g1_control_py lowstate_translator

# G1ArmSDK 和 lowstate_translator 都会发布 /joint_states
# 导致 joint_state_broadcaster 接收到重复数据
```

**解决方案:** 只使用 ros2_control 的 joint_state_broadcaster

### 2. **RViz Snap 库冲突**

如果 RViz 无法启动 (Snap libpthread 错误):
```bash
# 方法 1: 使用 env 前缀 (已在 launch 文件中配置)
prefix="env LD_LIBRARY_PATH=/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu:/opt/ros/humble/lib"

# 方法 2: 手动启动 RViz
source ~/g1ws/unitree_ros2/g1arm/install/setup.bash
LD_LIBRARY_PATH=/lib/x86_64-linux-gnu:/usr/lib/x86_64-linux-gnu:/opt/ros/humble/lib \
QT_QPA_PLATFORM=xcb \
rviz2 -d install/g1_moveit_config/share/g1_moveit_config/config/moveit.rviz
```

### 3. **控制器 spawner 超时**

如果控制器加载失败:
```bash
# 检查硬件接口是否激活
ros2 control list_hardware_interfaces

# 应该显示:
# command interfaces:
#   left_shoulder_pitch_joint/position [available] [claimed]
#   ...
# state interfaces:
#   left_shoulder_pitch_joint/position
#   left_shoulder_pitch_joint/velocity
#   ...
```

**调试 G1ArmSDK:**
```bash
# 检查 /lowstate 是否发布
ros2 topic hz /lowstate
# 应该是 ~1000 Hz

# 检查 /arm_sdk 是否发布
ros2 topic echo /arm_sdk --once
```

### 4. **MoveIt2 规划失败**

常见原因:
- 目标位姿超出工作空间
- 自碰撞检测失败
- IK 无解

**调试:**
```bash
# 检查 MoveGroup 日志
ros2 node info /move_group

# 查看规划日志
ros2 topic echo /move_group/display_planned_path
```

---

## 📊 性能指标

| 指标 | 数值 |
|------|------|
| 控制频率 | 200 Hz |
| /lowstate 频率 | ~1000 Hz |
| /joint_states 频率 | 200 Hz |
| 最大关节速度 | 20 rad/s |
| 规划时间 | < 10s |
| 执行时间 | 取决于轨迹 |
| 位置精度 | ±0.02 rad (~1.1°) |

---

## 🐛 故障排除

### 问题 1: ros2_control_node 无法激活硬件

**症状:**
```
[ros2_control_node]: Could not activate controller 'dual_arm_controller'
```

**检查:**
```bash
# 1. 确认 Unitree SDK 运行
ros2 topic list | grep lowstate

# 2. 检查硬件接口状态
ros2 control list_hardware_components
# 应该显示: G1ArmSDK [active]

# 3. 查看日志
ros2 run controller_manager ros2_control_node --ros-args --log-level debug
```

### 问题 2: MoveIt2 规划成功但机器人不动

**症状:**
```
[move_group]: Planning successful
[move_group]: Execution successful
# 但机器人没有移动
```

**检查:**
```bash
# 1. 确认控制器已激活
ros2 control list_controllers
# dual_arm_controller 应该是 active

# 2. 检查轨迹是否发送
ros2 topic echo /dual_arm_controller/joint_trajectory

# 3. 检查 /arm_sdk 是否更新
ros2 topic hz /arm_sdk
# 应该是 200 Hz
```

### 问题 3: 关节状态不更新

**症状:**
```
ros2 topic echo /joint_states
# 数据不变或频率很低
```

**检查:**
```bash
# 1. 确认 /lowstate 正常
ros2 topic hz /lowstate
ros2 topic echo /lowstate --once

# 2. 检查 G1ArmSDK read() 超时
# 查看日志中是否有 "/lowstate timed out" 警告

# 3. 确认 QoS 匹配
ros2 topic info /lowstate -v
# Publisher QoS: BEST_EFFORT
# Subscriber QoS: BEST_EFFORT (G1ArmSDK 已设置)
```

---

## 📚 参考资料

- [ros2_control 文档](https://control.ros.org/master/index.html)
- [MoveIt2 教程](https://moveit.picknik.ai/main/index.html)
- [Unitree SDK2 Python](https://github.com/unitreerobotics/unitree_sdk2_python)
- [G1 机器人文档](https://github.com/unitreerobotics/unitree_ros2)

---

## ✅ 检查清单

启动系统前确认:

- [ ] Unitree SDK 运行并发布 /lowstate
- [ ] 已 source 工作空间: `source ~/g1ws/unitree_ros2/g1arm/install/setup.bash`
- [ ] 网络配置正确 (CYCLONEDDS_URI, ROS_DOMAIN_ID)
- [ ] **没有**运行 lowstate_translator (避免冲突)
- [ ] ros2_controllers.yaml 中关节名称正确
- [ ] URDF 中 ros2_control 插件配置正确

运行时检查:

- [ ] `ros2 control list_controllers` 显示两个控制器都是 active
- [ ] `ros2 topic hz /joint_states` 显示 ~200 Hz
- [ ] `ros2 topic hz /lowstate` 显示 ~1000 Hz
- [ ] RViz 中机器人模型显示正常
- [ ] TF 树完整 (odom → pelvis → ... → wrist_yaw_link)

---

**最后更新:** 2025-10-27  
**维护者:** GitHub Copilot
