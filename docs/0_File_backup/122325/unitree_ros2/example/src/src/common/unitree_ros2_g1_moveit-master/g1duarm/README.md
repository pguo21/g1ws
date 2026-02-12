# G1 Dual Arm MoveIt2 Integration

基于Unitree G1人形机器人的MoveIt2双臂运动规划与控制系统。

---

## 📋 目录

- [项目概述](#项目概述)
- [系统架构](#系统架构)
- [依赖关系](#依赖关系)
- [系统逻辑](#系统逻辑)
- [编译与运行](#编译与运行)
- [数据结构](#数据结构)
- [常见问题](#常见问题)

---

## 项目概述

### 功能描述

`g1duarm`是Unitree G1人形机器人的双臂MoveIt2集成包，实现了：

- **运动规划**: 使用MoveIt2的CHOMP/OMPL规划器进行双臂轨迹规划
- **交互控制**: 通过RViz Interactive Markers拖动目标进行可视化规划
- **实时执行**: 500Hz控制频率的轨迹跟踪和电机命令发送
- **仿真支持**: 可在无真实机器人时使用模拟状态进行规划测试

### 架构模式

```
MoveIt2 ←→ FollowJointTrajectory Actions ←→ g1_moveit_bridge ←→ DDS (/lowcmd & /lowstate) ←→ G1 Robot
```

**核心特点**:
- ✅ 直接MoveIt2到Unitree DDS通信（无ros2_control中间层）
- ✅ 双臂独立控制（left_arm + right_arm planning groups）
- ✅ 实时关节状态反馈（/joint_states）
- ✅ 2ms控制周期，线程安全的缓冲区设计
- ✅ 支持仿真和实机两种模式

---

## 系统架构

### 包结构

项目包含三个核心软件包：

```
g1duarm/
├── src/
│   ├── g1_description/          # URDF模型和网格
│   ├── g1_moveit_config/        # MoveIt2配置
│   └── g1_rosControl/           # Bridge节点实现
├── build/
├── install/
└── log/
```

#### 1. **g1_description**
- **路径**: `g1duarm/src/g1_description/`
- **作用**: 提供G1机器人的完整URDF描述
- **关键文件**:
  - `urdf/g1.urdf`: 机器人运动学和几何模型
  - `meshes/`: 可视化和碰撞网格文件
  - `config/joint_limits.yaml`: 关节限位配置

#### 2. **g1_moveit_config**
- **路径**: `g1duarm/src/g1_moveit_config/`
- **作用**: MoveIt2运动规划配置
- **关键文件**:
  - `config/g1.srdf`: 语义机器人描述（planning groups, poses等）
  - `config/kinematics.yaml`: 运动学求解器配置（KDL）
  - `config/moveit_controllers.yaml`: 控制器映射
  - `config/chomp_planning.yaml`: CHOMP规划器参数
  - `launch/demo_pure_bridge.launch.py`: 主启动文件

#### 3. **g1_rosControl**
- **路径**: `g1duarm/src/g1_rosControl/`
- **作用**: MoveIt2与Unitree SDK的桥接节点
- **关键文件**:
  - `src/g1_moveit_bridge.cpp`: 核心桥接实现
  - `CMakeLists.txt`: 编译配置

### 外部依赖

#### 必需的ROS2包
- **MoveIt2** (humble): 运动规划框架
  - `moveit_core`
  - `moveit_ros_planning_interface`
  - `moveit_ros_planning`
  - `moveit_planners_chomp`
  - `moveit_planners_ompl`
  - `moveit_servo`
  - `moveit_visual_tools`

- **ROS2基础包**:
  - `rclcpp` / `rclcpp_action`
  - `sensor_msgs`
  - `trajectory_msgs`
  - `control_msgs`
  - `tf2_ros`

#### Unitree SDK依赖
- **路径**: `unitree_ros2/example/src/`
- **关键包含**:
  - `include/g1/g1_loco_client.hpp`: 运动控制客户端
  - `include/g1/g1_motion_switch_client.hpp`: 模式切换
  - `include/unitree/idl/hg/LowCmd_.hpp`: 低级命令消息
  - `include/unitree/idl/hg/LowState_.hpp`: 低级状态消息

#### 环境配置文件
- **路径**: `unitree_ros2/setup_local.sh`
- **作用**: 设置ROS2和Unitree SDK环境变量
- **关键变量**:
  ```bash
  UNITREE_SDK_CONFIG_DIR=/home/steve/g1ws/unitree_ros2/example/src/resource/
  ```

---

## 系统逻辑

### 节点架构图

```
┌─────────────────────────────────────────────────────────────────┐
│                         RViz (GUI)                              │
│  - 3D Visualization                                             │
│  - Interactive Markers (拖动目标)                                │
│  - Motion Planning Panel                                       │
└─────────────────┬───────────────────────────────────────────────┘
                  │
                  ↓
┌─────────────────────────────────────────────────────────────────┐
│                    move_group (Node)                            │
│  - Planning Pipeline: CHOMP/OMPL                                │
│  - Collision Checking                                           │
│  - Trajectory Processing                                        │
│  - MoveGroup Action Server                                      │
└─────────────────┬───────────────────────────────────────────────┘
                  │
                  │ FollowJointTrajectory Actions
                  ↓
┌─────────────────────────────────────────────────────────────────┐
│              g1_moveit_bridge (Node)                            │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  Left Arm Controller (Action Server)                   │    │
│  │  - /left_arm_controller/follow_joint_trajectory        │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  Right Arm Controller (Action Server)                  │    │
│  │  - /right_arm_controller/follow_joint_trajectory       │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  TrajectoryControl (2ms Timer)                         │    │
│  │  - Trajectory interpolation                            │    │
│  │  - Motor command generation                            │    │
│  │  - Buffer: motor_command_buffer_                       │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  LowCommandWriter (2ms Timer)                          │    │
│  │  - Read from motor_command_buffer_                     │    │
│  │  - Publish to /lowcmd (DDS)                            │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  LowStateReader (Subscriber)                           │    │
│  │  - Subscribe /lowstate (DDS)                           │    │
│  │  - Update motor_state_buffer_                          │    │
│  └────────────────────────────────────────────────────────┘    │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐    │
│  │  PublishJointStates (10ms Timer)                       │    │
│  │  - Publish to /joint_states                            │    │
│  └────────────────────────────────────────────────────────┘    │
└─────────────────┬───────────────────────────────────────────────┘
                  │
                  │ DDS Topics
                  ↓
┌─────────────────────────────────────────────────────────────────┐
│                      G1 Robot Hardware                          │
│  - 29 Motors (14 for arms: 7 DOF × 2)                          │
│  - Real-time motor control & feedback                          │
└─────────────────────────────────────────────────────────────────┘
```

### 核心节点详解

#### 1. **move_group**
- **类型**: MoveIt2核心节点
- **功能**:
  - 接收RViz的规划请求
  - 运行CHOMP/OMPL规划算法
  - 碰撞检测和轨迹优化
  - 通过Action调用控制器执行轨迹
- **发布**:
  - `/monitored_planning_scene`: 规划场景
  - `/trajectory_execution_event`: 执行事件
- **订阅**:
  - `/joint_states`: 关节状态反馈

#### 2. **g1_moveit_bridge**
- **类型**: 自定义ROS2节点
- **功能**: 三层架构设计

##### Action Server层
```cpp
// 左臂控制器
rclcpp_action::Server<FollowJointTrajectory>::SharedPtr left_arm_action_server_;
// 接收MoveIt2发送的轨迹，存储到left_trajectory_

// 右臂控制器
rclcpp_action::Server<FollowJointTrajectory>::SharedPtr right_arm_action_server_;
// 接收MoveIt2发送的轨迹，存储到right_trajectory_
```

##### 轨迹控制层 (TrajectoryControl - 2ms)
```cpp
void TrajectoryControl() {
    // 1. 获取当前电机状态（真实或模拟）
    // 2. 为所有电机设置默认命令（保持当前位置）
    // 3. 如果有活跃轨迹，计算插值点
    // 4. 更新对应关节的目标位置
    // 5. 写入motor_command_buffer_
}
```

##### 底层通信层
```cpp
// 发送命令 (LowCommandWriter - 2ms)
void LowCommandWriter() {
    // 从buffer读取电机命令
    // 发布到/lowcmd (DDS)
}

// 接收状态 (LowStateReader - callback)
void LowStateCallback(unitree_hg::msg::LowState msg) {
    // 更新motor_state_buffer_
    // 提供真实电机反馈
}

// 关节状态发布 (PublishJointStates - 10ms)
void PublishJointStates() {
    // 转换电机索引到关节名称
    // 发布/joint_states供MoveIt2使用
}
```

#### 3. **robot_state_publisher**
- **功能**: 发布TF树
- **订阅**: `/joint_states`
- **发布**: `/tf`, `/tf_static`

#### 4. **rviz2**
- **功能**: 可视化和交互界面
- **订阅**: `/tf`, `/joint_states`, `/monitored_planning_scene`
- **发布**: Interactive Marker命令

### 通信主题

| 主题名称 | 类型 | 方向 | 频率 | 说明 |
|---------|------|------|------|------|
| `/lowcmd` | `unitree_hg::msg::LowCmd` | Bridge → Robot | 500Hz | 电机目标位置、增益等 |
| `/lowstate` | `unitree_hg::msg::LowState` | Robot → Bridge | ~500Hz | 电机实际位置、速度等 |
| `/joint_states` | `sensor_msgs::msg::JointState` | Bridge → MoveIt2 | 100Hz | 关节状态（MoveIt2格式） |
| `/monitored_planning_scene` | `moveit_msgs::msg::PlanningScene` | move_group → * | 变化时 | 规划场景 |

### 数据流向

```
用户拖动Interactive Marker
    ↓
RViz发送目标位姿
    ↓
move_group规划轨迹 (CHOMP)
    ↓
通过Action发送到g1_moveit_bridge
    ↓
TrajectoryControl插值计算
    ↓
motor_command_buffer_ (线程安全)
    ↓
LowCommandWriter读取并发布
    ↓
/lowcmd → G1 Robot执行
    ↓
/lowstate ← 反馈实际状态
    ↓
motor_state_buffer_更新
    ↓
/joint_states发布给MoveIt2
    ↓
更新RViz显示
```

---

## 依赖关系

### 文件路径映射

```
/home/steve/g1ws/
├── unitree_ros2/                    # Unitree SDK和示例
│   ├── setup_local.sh               # 主环境配置脚本 ⭐
│   ├── example/src/                 # Unitree SDK头文件
│   │   ├── include/                 # C++ API
│   │   └── resource/                # DDS配置
│   └── g1duarm/                     # 本项目 ⭐
│       └── src/
│           ├── g1_description/
│           ├── g1_moveit_config/
│           └── g1_rosControl/
└── ws_moveit/                       # MoveIt2工作空间
    └── install/                     # MoveIt2安装包
```

### setup_local.sh分析

**位置**: `/home/steve/g1ws/unitree_ros2/setup_local.sh`

**核心内容**:
```bash
#!/bin/bash

# 1. Source ROS2 Humble
source /opt/ros/humble/setup.bash

# 2. Source MoveIt2工作空间
source /home/steve/g1ws/ws_moveit/install/setup.bash

# 3. Source Unitree示例工作空间
source /home/steve/g1ws/unitree_ros2/example/install/setup.bash
source /home/steve/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash

# 4. Source g1duarm工作空间
source /home/steve/g1ws/unitree_ros2/g1duarm/install/setup.bash

# 5. 设置Unitree SDK配置目录 ⭐⭐⭐
export UNITREE_SDK_CONFIG_DIR=/home/steve/g1ws/unitree_ros2/example/src/resource/

# 6. 配置DDS
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI=file:///home/steve/g1ws/unitree_ros2/g1duarm/cyclonedds.xml
```

**⚠️ 实机操作注意事项**:
1. **必须先source**: 每次新终端都要执行
   ```bash
   source /home/steve/g1ws/unitree_ros2/setup_local.sh
   ```

2. **网络配置**: 实机时需要修改`cyclonedds.xml`中的网络接口
   ```xml
   <NetworkInterfaceAddress>your_ethernet_interface</NetworkInterfaceAddress>
   ```

3. **SDK配置目录**: `UNITREE_SDK_CONFIG_DIR`必须指向正确的resource目录

---

## 编译与运行

### 编译流程

#### 完整编译
```bash
# 1. 进入工作空间
cd /home/steve/g1ws/unitree_ros2/g1duarm

# 2. Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 编译所有包
colcon build --packages-select g1_description g1_moveit_config g1_rosControl

# 4. 重新source安装空间
source install/setup.bash
```

#### 单独编译bridge节点
```bash
cd /home/steve/g1ws/unitree_ros2/g1duarm
colcon build --packages-select g1_rosControl
source install/setup.bash
```

### 运行系统

#### 仿真模式（无真实机器人）
```bash
# Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 启动完整系统
cd /home/steve/g1ws/unitree_ros2/g1duarm
ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py
```

**预期输出**:
```
[move_group] You can start planning now!
[g1_moveit_bridge] G1 Example Node with MoveIt2 Bridge Initialized
[g1_moveit_bridge] TrajectoryControl: using simulated motor state (no /lowstate data)
```

#### 实机模式

**前置条件**:
1. G1机器人已开机并连接网络
2. 主机与机器人在同一网段
3. DDS配置正确

**启动步骤**:
```bash
# 1. 确认网络连接
ping <robot_ip>

# 2. Source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 启动系统
cd /home/steve/g1ws/unitree_ros2/g1duarm
ros2 launch src/g1_moveit_config/launch/demo_pure_bridge.launch.py

# 4. 检查是否收到真实数据
# 应该看到: "TrajectoryControl: using real motor state" (不再有WARNING)
```

### 使用流程

1. **等待系统初始化**
   - RViz窗口打开
   - 看到"You can start planning now!"

2. **选择Planning Group**
   - 在Motion Planning面板选择`left_arm`或`dual_arm`

3. **设置目标**
   - 拖动Interactive Marker到目标位置
   - 或在"Planning"标签设置Goal State

4. **规划**
   - 点击"Plan"按钮
   - 查看规划结果（轨迹可视化）

5. **执行**
   - 点击"Execute"执行规划的轨迹
   - 或点击"Plan & Execute"一步完成

---

## 数据结构

### 1. LowCmd (电机命令)

**定义**: `unitree_hg::msg::LowCmd`
**路径**: `unitree/idl/hg/LowCmd_.hpp`

```cpp
struct LowCmd {
    uint8_t mode_pr;              // PR模式 (0=PR_MODE, 1=AB_MODE)
    uint8_t mode_machine;         // 机器模式
    
    // 29个电机的命令
    MotorCmd motor_cmd[29];       // 索引0-28
    
    uint32_t crc;                 // CRC校验
};

struct MotorCmd {
    uint8_t mode;                 // 电机模式 (0=Disable, 1=Enable)
    float q;                      // 目标位置 (rad) ⭐
    float dq;                     // 目标速度 (rad/s)
    float tau;                    // 前馈力矩 (N·m)
    float kp;                     // 位置增益 ⭐
    float kd;                     // 速度增益 ⭐
};
```

**电机索引映射** (关键):
```cpp
// 左臂: 15-21 (7个电机)
LEFT_SHOULDER_PITCH = 15  // 肩关节俯仰
LEFT_SHOULDER_ROLL  = 16  // 肩关节翻滚
LEFT_SHOULDER_YAW   = 17  // 肩关节偏航
LEFT_ELBOW          = 18  // 肘关节
LEFT_WRIST_YAW      = 19  // 腕关节偏航
LEFT_WRIST_ROLL     = 20  // 腕关节翻滚
LEFT_WRIST_PITCH    = 21  // 腕关节俯仰

// 右臂: 22-28 (7个电机)
RIGHT_SHOULDER_PITCH = 22
RIGHT_SHOULDER_ROLL  = 23
RIGHT_SHOULDER_YAW   = 24
RIGHT_ELBOW          = 25
RIGHT_WRIST_YAW      = 26
RIGHT_WRIST_ROLL     = 27
RIGHT_WRIST_PITCH    = 28
```

**增益参数** (按电机类型):
```cpp
enum MotorType { GEARBOX_S = 0, GEARBOX_M = 1, GEARBOX_L = 2 };

float GetMotorKp(MotorType type) {
    if (type == GEARBOX_S) return 40.0f;   // 手臂电机
    if (type == GEARBOX_M) return 80.0f;   // 中型电机
    if (type == GEARBOX_L) return 120.0f;  // 大型电机
}

float GetMotorKd(MotorType type) {
    if (type == GEARBOX_S) return 1.0f;
    if (type == GEARBOX_M) return 2.0f;
    if (type == GEARBOX_L) return 3.0f;
}
```

### 2. LowState (电机状态)

**定义**: `unitree_hg::msg::LowState`

```cpp
struct LowState {
    // 29个电机的状态
    MotorState motor_state[29];
    
    // IMU数据
    IMUState imu_state;
    
    uint32_t crc;
};

struct MotorState {
    uint8_t mode;                 // 当前模式
    float q;                      // 实际位置 (rad) ⭐
    float dq;                     // 实际速度 (rad/s)
    float ddq;                    // 加速度 (rad/s²)
    float tau_est;                // 估计力矩 (N·m)
    int16_t q_raw;                // 原始编码器值
    int16_t dq_raw;               // 原始速度
    int16_t ddq_raw;              // 原始加速度
    int8_t temperature;           // 温度 (°C)
    uint32_t lost;                // 丢包计数
};
```

### 3. JointState (ROS2标准)

**定义**: `sensor_msgs::msg::JointState`

```cpp
struct JointState {
    std_msgs::Header header;
    
    std::vector<std::string> name;      // 关节名称
    std::vector<double> position;       // 关节位置 (rad)
    std::vector<double> velocity;       // 关节速度 (rad/s)
    std::vector<double> effort;         // 关节力/力矩 (N or N·m)
};
```

**示例**:
```
name: ['left_shoulder_pitch', 'left_shoulder_roll', ...]
position: [-0.122, 0.034, ...]  # 来自motor_state[15].q, motor_state[16].q, ...
velocity: [0.0, 0.0, ...]
```

### 4. FollowJointTrajectory (Action)

**定义**: `control_msgs::action::FollowJointTrajectory`

```cpp
// Goal
struct Goal {
    trajectory_msgs::JointTrajectory trajectory;
    // trajectory.joint_names: ["left_shoulder_pitch", ...]
    // trajectory.points[]: 轨迹点序列
};

struct JointTrajectoryPoint {
    std::vector<double> positions;      // 目标位置
    std::vector<double> velocities;     // 目标速度
    builtin_interfaces::Duration time_from_start;  // 时间戳
};

// Result
struct Result {
    int32_t error_code;                 // 执行结果
    std::string error_string;
};

// Feedback
struct Feedback {
    std_msgs::Header header;
    std::vector<std::string> joint_names;
    JointTrajectoryPoint desired;       // 期望状态
    JointTrajectoryPoint actual;        // 实际状态
    JointTrajectoryPoint error;         // 误差
};
```

### 5. 内部数据结构 (g1_moveit_bridge)

```cpp
// 电机命令缓冲区
struct MotorCommand {
    std::array<float, 29> q_target;     // 目标位置
    std::array<float, 29> dq_target;    // 目标速度
    std::array<float, 29> kp;           // 位置增益
    std::array<float, 29> kd;           // 速度增益
    std::array<float, 29> tau_ff;       // 前馈力矩
};

// 电机状态缓冲区
struct MotorState {
    std::array<float, 29> q;            // 实际位置
    std::array<float, 29> dq;           // 实际速度
};

// 线程安全数据缓冲区
template<typename T>
class DataBuffer {
    void SetData(const T &new_data);    // 写入（TrajectoryControl调用）
    std::shared_ptr<const T> GetData(); // 读取（LowCommandWriter调用）
private:
    std::shared_ptr<T> data_;
    std::shared_mutex mutex_;           // 读写锁
};
```

---

## 常见问题

### 1. 配置问题

#### ❌ 问题: move_group崩溃，提示"No root/virtual joint"
**原因**: SRDF中virtual_joint配置错误

**解决方案**:
```xml
<!-- g1duarm/src/g1_moveit_config/config/g1.srdf -->
<!-- ❌ 错误: child是torso_link -->
<virtual_joint name="virtual_joint" type="fixed" parent_frame="odom" child_link="torso_link"/>

<!-- ✅ 正确: child是pelvis（URDF的root） -->
<virtual_joint name="virtual_joint" type="fixed" parent_frame="odom" child_link="pelvis"/>
```

#### ❌ 问题: Interactive Markers不显示
**原因**: RViz节点缺少kinematics参数

**解决方案**:
```python
# g1duarm/src/g1_moveit_config/launch/demo_pure_bridge.launch.py
rviz_node = Node(
    package='rviz2',
    executable='rviz2',
    parameters=[
        robot_description,
        robot_description_semantic,
        robot_description_kinematics,  # ⭐ 必须添加这一行
        kinematics_yaml,
    ],
)
```

#### ❌ 问题: "Controller dual_arm_controller not found"
**原因**: moveit_controllers.yaml中的控制器名称与bridge不匹配

**解决方案**:
```yaml
# ❌ 错误配置
controller_names:
  - dual_arm_controller

# ✅ 正确配置（匹配bridge的action servers）
controller_names:
  - left_arm_controller
  - right_arm_controller
```

### 2. 编译问题

#### ❌ 问题: 找不到Unitree SDK头文件
**错误信息**:
```
fatal error: unitree/idl/hg/LowCmd_.hpp: No such file or directory
```

**解决方案**:
```bash
# 1. 确认SDK路径存在
ls /home/steve/g1ws/unitree_ros2/example/src/include/unitree/

# 2. 重新source环境
source /home/steve/g1ws/unitree_ros2/setup_local.sh

# 3. 检查CMakeLists.txt中的include路径
include_directories(
  ../../../example/src/include  # 相对路径
)
```

#### ❌ 问题: MoveIt2库找不到
**解决方案**:
```bash
# 1. 确认MoveIt2已安装
apt list --installed | grep moveit

# 2. Source MoveIt2工作空间
source /home/steve/g1ws/ws_moveit/install/setup.bash

# 3. 或安装系统版本
sudo apt install ros-humble-moveit
```

### 3. 运行时问题

#### ❌ 问题: 轨迹执行超时 "Controller failed with error TIMED_OUT"
**原因**: frame_index循环逻辑错误导致succeed()未调用

**已修复**: `g1_moveit_bridge.cpp` line 523-530
```cpp
// ✅ 修复后的逻辑
size_t frame_index = left_trajectory_.points.size();  // 默认为最后
for (size_t i = 0; i < left_trajectory_.points.size(); ++i) {
    double point_time = ...;
    if (elapsed <= point_time) {
        frame_index = i;  // 只有未超时才更新
        break;
    }
}
// 现在当elapsed > 所有点时间，frame_index = points.size()，触发完成
```

#### ❌ 问题: "using simulated motor state (no /lowstate data)"
**情况1 - 正常**: 仿真模式，无真实机器人
**情况2 - 异常**: 实机模式但未收到数据

**排查步骤**:
```bash
# 1. 检查/lowstate话题
ros2 topic list | grep lowstate

# 2. 检查是否有数据
ros2 topic echo /lowstate --once

# 3. 检查DDS配置
echo $RMW_IMPLEMENTATION  # 应该是 rmw_cyclonedds_cpp
echo $CYCLONEDDS_URI      # 应该指向cyclonedds.xml

# 4. 检查网络连接（实机）
ping <robot_ip>
```

#### ❌ 问题: 电机命令发送但机器人不动
**可能原因**:
1. **模式未切换**: 机器人未进入运动控制模式
2. **增益为零**: kp/kd值未正确设置
3. **安全保护**: 机器人检测到异常并锁定

**排查**:
```bash
# 1. 检查/lowcmd发布的内容
ros2 topic echo /lowcmd --once

# 应该看到:
# motor_cmd[15].q: -0.122      # 非零目标位置
# motor_cmd[15].kp: 40.0       # 正确增益
# motor_cmd[15].kd: 1.0
# motor_cmd[15].mode: 1        # Enable

# 2. 确认TrajectoryControl正在运行
# 日志应该显示正在处理轨迹点
```

### 4. 性能问题

#### ⚠️ 注意: 控制频率
- **TrajectoryControl**: 2ms (500Hz)
- **LowCommandWriter**: 2ms (500Hz)
- **PublishJointStates**: 10ms (100Hz)

**保持高频率的重要性**:
- 低于100Hz可能导致轨迹跟踪不平滑
- 与Unitree SDK的期望频率匹配

### 5. 规划失败

#### ❌ 问题: "PLANNING_FAILED" 或 "NO_SOLUTION_FOUND"
**常见原因**:
1. 目标不可达（IK无解）
2. 碰撞检测失败
3. 规划时间不足

**解决方案**:
```yaml
# 调整规划器参数 (g1duarm/src/g1_moveit_config/config/chomp_planning.yaml)
chomp:
  planning_time_limit: 10.0      # 增加规划时间
  max_iterations: 200            # 增加迭代次数
  
  ridge_factor: 0.01             # 调整平滑度
  learning_rate: 0.01
```

**使用不同规划器**:
```python
# 在RViz Motion Planning面板
# Context标签 → Planning Library → 选择 OMPL 或 CHOMP
```

### 6. SRDF Planning Groups配置

#### ⚠️ 注意: 不要使用chain定义
**错误配置**:
```xml
<!-- ❌ Chain方式容易出错 -->
<group name="left_arm">
    <chain base_link="torso_link" tip_link="left_wrist_pitch_link"/>
</group>
```

**正确配置**:
```xml
<!-- ✅ 明确列出所有关节 -->
<group name="left_arm">
    <joint name="left_shoulder_pitch"/>
    <joint name="left_shoulder_roll"/>
    <joint name="left_shoulder_yaw"/>
    <joint name="left_elbow"/>
    <joint name="left_wrist_yaw"/>
    <joint name="left_wrist_roll"/>
    <joint name="left_wrist_pitch"/>
</group>
```

---

## 调试技巧

### 查看话题
```bash
# 列出所有话题
ros2 topic list

# 查看关键话题
ros2 topic echo /joint_states
ros2 topic echo /lowcmd
ros2 topic echo /lowstate

# 查看话题频率
ros2 topic hz /lowcmd
```

### 查看节点信息
```bash
# 列出所有节点
ros2 node list

# 查看节点详情
ros2 node info /g1_moveit_bridge

# 查看action servers
ros2 action list
```

### 查看TF树
```bash
# 安装工具
sudo apt install ros-humble-tf2-tools

# 查看TF树
ros2 run tf2_tools view_frames

# 生成tf_tree.pdf
evince frames.pdf
```

### RViz可视化
- **Displays → MotionPlanning → Query Goal State**: 查看目标位姿
- **Displays → MotionPlanning → Planned Path**: 查看规划轨迹
- **Displays → TF**: 查看坐标系
- **Displays → RobotModel**: 调整机器人透明度

---

## 参考资料

- [MoveIt2 Documentation](https://moveit.picknik.ai/humble/index.html)
- [Unitree Robotics SDK](https://github.com/unitreerobotics)
- [ROS2 Humble Documentation](https://docs.ros.org/en/humble/)
- [CHOMP Planner](http://www.nathanratliff.com/thesis-research/chomp)

---

## 维护者

- **项目**: G1 Dual Arm MoveIt2 Integration
- **版本**: 1.0.0
- **ROS版本**: ROS2 Humble
- **MoveIt版本**: MoveIt2 2.5.x

---

## License

本项目遵循 [Apache 2.0 License](LICENSE)