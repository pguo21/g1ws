# 🤖 G1 MoveIt2 完整解读 - 小白版

## 📖 目录
1. [什么是 MoveIt2？](#什么是-moveit2)
2. [文件结构总览](#文件结构总览)
3. [核心概念详解](#核心概念详解)
4. [配置文件详解](#配置文件详解)
5. [启动流程](#启动流程)
6. [数据流向](#数据流向)
7. [常见问题](#常见问题)

---

## 什么是 MoveIt2？

MoveIt2 就像是机器人手臂的"导航系统"。想象你要伸手去拿一杯水：

- **你的目标**：手要移动到水杯位置
- **MoveIt2 的工作**：
  1. 计算怎么移动关节（肩膀、肘部、腕部）才能让手到达目标
  2. 确保移动过程中不会撞到东西
  3. 规划一条平滑的路径
  4. 发送指令让机器人执行

---

## 文件结构总览

```
g1arm/
└── src/
    ├── g1_description/          # 机器人外观和物理结构
    │   ├── urdf/                # 机器人的"身体数据"
    │   │   └── g1_body29_hand14.urdf  # 完整的机器人模型
    │   └── launch/
    │       └── g1_description.launch.py
    │
    ├── g1_moveit_config/        # ⭐ MoveIt2 核心配置
    │   ├── config/              # 所有配置文件
    │   │   ├── g1.srdf          # 机器人"语义"信息（哪些是手臂，哪些要碰撞检测）
    │   │   ├── g1.urdf.xacro    # 组装完整的 URDF
    │   │   ├── g1.ros2_control.xacro  # ros2_control 硬件接口
    │   │   ├── kinematics.yaml  # 运动学求解器配置
    │   │   ├── ros2_controllers.yaml  # 控制器参数
    │   │   ├── joint_limits.yaml     # 关节限制
    │   │   ├── initial_positions.yaml # 初始姿态
    │   │   └── moveit.rviz      # RViz 可视化配置
    │   │
    │   └── launch/              # 启动文件
    │       ├── demo.launch.py   # ⭐ 主启动文件（启动完整系统）
    │       ├── move_group.launch.py      # MoveIt2 规划节点
    │       ├── ros2_control.launch.py    # 硬件控制
    │       ├── rsp.launch.py             # robot_state_publisher
    │       └── static_virtual_joint_tfs.launch.py  # 虚拟关节 TF
    │
    ├── g1_control_cpp/          # 硬件接口实现
    │   └── src/
    │       └── g1_arm_sdk.cpp   # ⭐ 与真实机器人通信的代码
    │
    └── g1_bringup/              # 启动脚本
        └── launch/
```

---

## 核心概念详解

### 🔹 1. URDF (Unified Robot Description Format)
**中文**：统一机器人描述格式

**作用**：就像机器人的"身份证"，描述：
- 机器人有哪些部件（link）
- 部件之间如何连接（joint）
- 每个部件的形状、重量、位置

**在 G1 中**：
```
文件：g1_description/urdf/g1_body29_hand14.urdf
包含：29个身体关节 + 14个手指关节
```

**示例**（简化版）：
```xml
<link name="left_shoulder_pitch_link">
  <!-- 肩部关节的形状、重量等 -->
</link>

<joint name="left_shoulder_pitch_joint" type="revolute">
  <parent link="torso_link"/>      <!-- 父部件：躯干 -->
  <child link="left_shoulder_pitch_link"/>  <!-- 子部件：肩部 -->
  <axis xyz="0 1 0"/>              <!-- 旋转轴方向 -->
  <limit lower="-2.53" upper="2.88"/>  <!-- 转动角度限制 -->
</joint>
```

---

### 🔹 2. SRDF (Semantic Robot Description Format)
**中文**：语义机器人描述格式

**作用**：在 URDF 基础上，添加"智能信息"：
- 哪些关节组成"左臂"、"右臂"
- 哪些部件不需要碰撞检测（比如相邻的手指）
- 预定义的姿态（比如"home"姿态）

**在 G1 中** (`g1_moveit_config/config/g1.srdf`)：

```xml
<!-- 定义左臂：从躯干到左手腕 -->
<group name="left_arm">
    <chain base_link="torso_link" tip_link="left_wrist_yaw_link"/>
</group>

<!-- 定义右臂：从躯干到右手腕 -->
<group name="right_arm">
    <chain base_link="torso_link" tip_link="right_wrist_yaw_link"/>
</group>

<!-- 定义双臂组合 -->
<group name="dual_arm">
    <group name="left_arm"/>
    <group name="right_arm"/>
</group>

<!-- 预定义姿态：左臂 home 位置 -->
<group_state name="left_home" group="left_arm">
    <joint name="left_shoulder_pitch_joint" value="0"/>
    <joint name="left_shoulder_roll_joint" value="1.5088"/>
    <joint name="left_elbow_joint" value="-0.1"/>
    <!-- ... 其他关节 -->
</group_state>

<!-- 禁用不必要的碰撞检测 -->
<disable_collisions link1="left_elbow_link" link2="left_wrist_roll_link" reason="User"/>
```

**为什么需要 SRDF？**
- URDF 只知道"物理结构"
- SRDF 添加"语义理解"，告诉 MoveIt2：
  - "这7个关节组成左臂"
  - "肘部和腕部很近，不用检测碰撞"
  - "home姿态是这样的"

---

### 🔹 3. ros2_control
**中文**：ROS2 控制框架

**作用**：管理机器人硬件和控制器的"中间层"

**三个核心组件**：

#### A. Hardware Interface（硬件接口）
**文件**：`g1.ros2_control.xacro`

**作用**：定义如何与硬件通信
- 读取：从机器人获取关节位置、速度
- 写入：发送位置指令给机器人

**在 G1 中**：
```xml
<hardware>
    <!-- 使用自定义插件与 G1 机器人通信 -->
    <plugin>g1_control_cpp/G1ArmSDK</plugin>
</hardware>

<!-- 为每个关节定义接口 -->
<joint name="left_shoulder_pitch_joint">
    <command_interface name="position"/>    <!-- 可以发送位置指令 -->
    <state_interface name="position"/>      <!-- 可以读取位置 -->
    <state_interface name="velocity"/>      <!-- 可以读取速度 -->
</joint>
```

**实际代码**：`g1_control_cpp/src/g1_arm_sdk.cpp`
- 订阅 `/lowstate` topic（机器人状态）
- 发布 `/arm_sdk` topic（控制指令）
- 转换 ros2_control 格式和机器人 SDK 格式

#### B. Controller Manager（控制器管理器）
**作用**：管理所有控制器，协调它们的运行

**在 G1 中运行的控制器**：
1. `joint_state_broadcaster`：发布关节状态到 `/joint_states`
2. `dual_arm_controller`：接收轨迹并执行

#### C. Controllers（控制器）
**文件**：`ros2_controllers.yaml`

**dual_arm_controller（双臂控制器）**：
```yaml
dual_arm_controller:
  ros__parameters:
    joints:
      # 左臂 7 个关节
      - left_shoulder_pitch_joint
      - left_shoulder_roll_joint
      - left_shoulder_yaw_joint
      - left_elbow_joint
      - left_wrist_roll_joint
      - left_wrist_pitch_joint
      - left_wrist_yaw_joint
      # 右臂 7 个关节
      - right_shoulder_pitch_joint
      # ... 等等

    command_interfaces:
      - position    # 接收位置指令

    state_interfaces:
      - position    # 读取位置
      - velocity    # 读取速度

    # 控制参数
    state_publish_rate: 200.0  # 每秒发布 200 次状态
    goal_time: 0.5             # 到达目标的时间容差
```

---

### 🔹 4. Kinematics Solver（运动学求解器）
**中文**：运动学求解器

**作用**：解决两个问题
1. **正向运动学（FK）**：已知关节角度 → 计算手腕位置
   - 输入：7个关节角度
   - 输出：手腕的 XYZ 位置和姿态

2. **逆向运动学（IK）**：已知目标位置 → 计算关节角度
   - 输入：手腕的目标 XYZ 位置
   - 输出：需要的7个关节角度

**在 G1 中** (`kinematics.yaml`)：
```yaml
left_arm:
  kinematics_solver: kdl_kinematics_plugin/KDLKinematicsPlugin
  kinematics_solver_timeout: 0.05  # 50毫秒内找到解
  kinematics_solver_attempts: 3    # 最多尝试3次

right_arm:
  kinematics_solver: kdl_kinematics_plugin/KDLKinematicsPlugin
  kinematics_solver_timeout: 0.05
  kinematics_solver_attempts: 3
```

**为什么重要？**
当你说"把左手移动到 (0.5, 0.3, 0.8)" 时：
- MoveIt2 用 IK 计算出需要的关节角度
- 然后控制器让关节移动到那些角度
- 最终手就到了目标位置

---

### 🔹 5. TF (Transform)
**中文**：坐标变换

**作用**：跟踪所有部件之间的位置关系

**在 G1 中的 TF 树**：
```
odom (世界坐标)
  └─ pelvis (骨盆)
      ├─ torso_link (躯干)
      │   ├─ left_shoulder_pitch_link (左肩)
      │   │   └─ left_shoulder_roll_link
      │   │       └─ left_shoulder_yaw_link
      │   │           └─ left_elbow_link (左肘)
      │   │               └─ left_wrist_roll_link
      │   │                   └─ left_wrist_pitch_link
      │   │                       └─ left_wrist_yaw_link (左手腕)
      │   │
      │   └─ right_shoulder_pitch_link (右肩)
      │       └─ ... (类似左臂)
      │
      ├─ left_hip_... (左腿)
      └─ right_hip_... (右腿)
```

**话题**：
- `/tf`：动态变换（关节运动产生）
- `/tf_static`：静态变换（固定不变的，如传感器位置）

**问题**：`floating_base_joint`
```xml
<joint name="floating_base_joint" type="floating">
  <parent link="odom"/>
  <child link="pelvis"/>
</joint>
```
这是一个**虚拟关节**（机器人没有固定在地上，可以移动）
- 需要发布 `odom → pelvis` 的 TF
- 当前配置可能缺少这个发布器 ⚠️

---

## 配置文件详解

### 📄 `demo.launch.py` - 主启动文件

**作用**：一键启动完整的 MoveIt2 系统

**内部调用**（通过 MoveIt2 工具）：
```python
def generate_launch_description():
    moveit_config = MoveItConfigsBuilder("g1", package_name="g1_moveit_config").to_moveit_configs()
    return generate_demo_launch(moveit_config)
```

`generate_demo_launch` 会启动：
1. `robot_state_publisher`：发布机器人 TF
2. `move_group`：MoveIt2 规划节点
3. `ros2_control_node`：硬件控制
4. `controller spawners`：启动控制器
5. `rviz2`：可视化界面

---

### 📄 `g1.ros2_control.xacro` - 硬件接口

**关键部分**：
```xml
<hardware>
    <plugin>g1_control_cpp/G1ArmSDK</plugin>
</hardware>
```

**G1ArmSDK 做什么**（`g1_arm_sdk.cpp`）：

```cpp
// 订阅机器人状态
motor_state_subscriber_ = node_->create_subscription<unitree_hg::msg::LowState>(
    "/lowstate", 
    qos, 
    std::bind(&G1ArmSDK::state_callback, this, std::placeholders::_1)
);

// 发布控制指令
arm_sdk_publisher_ = node_->create_publisher<unitree_hg::msg::LowCmd>(
    "/arm_sdk",
    rclcpp::SystemDefaultsQoS()
);

// 状态回调：读取关节数据
void state_callback(const unitree_hg::msg::LowState::SharedPtr msg) {
    for (int j = 0; j < 14; j++) {  // 14个关节（双臂）
        hw_states_positions_[j] = msg->motor_state[j].q;      // 位置
        hw_states_velocities_[j] = msg->motor_state[j].dq;    // 速度
    }
}

// 写入函数：发送控制指令
return_type write(...) {
    unitree_hg::msg::LowCmd cmd;
    for (int j = 0; j < 14; j++) {
        cmd.motor_cmd[j].q = hw_commands_[j];    // 目标位置
        cmd.motor_cmd[j].mode = 0;               // 位置控制模式
    }
    arm_sdk_publisher_->publish(cmd);
}
```

**数据流**：
```
真实机器人 → /lowstate → G1ArmSDK → ros2_control
ros2_control → G1ArmSDK → /arm_sdk → 真实机器人
```

---

### 📄 `ros2_controllers.yaml` - 控制器配置

**关键参数解释**：

```yaml
dual_arm_controller:
  ros__parameters:
    # 控制哪些关节
    joints:
      - left_shoulder_pitch_joint
      - left_shoulder_roll_joint
      # ... 14 个关节

    # 接口类型
    command_interfaces:
      - position    # 发送位置指令

    state_interfaces:
      - position    # 读取位置
      - velocity    # 读取速度

    # 发布频率
    state_publish_rate: 200.0  # Hz

    # 容差设置
    constraints:
      goal_time: 0.5  # 允许0.5秒误差到达目标
      
      left_elbow_joint:
        trajectory: 0.05  # 轨迹执行时允许 ±0.05 弧度误差
        goal: 0.02        # 目标位置允许 ±0.02 弧度误差
```

**为什么需要容差？**
- 真实机器人不可能完美到达精确位置
- 设置合理的容差可以避免一直"振荡"
- `trajectory: 0.05` 表示执行过程中可以偏离一点
- `goal: 0.02` 表示最终要更精确

---

### 📄 `kinematics.yaml` - 运动学配置

```yaml
left_arm:
  kinematics_solver: kdl_kinematics_plugin/KDLKinematicsPlugin
  kinematics_solver_search_resolution: 0.005  # 搜索精度（弧度）
  kinematics_solver_timeout: 0.05             # 50毫秒超时
  kinematics_solver_attempts: 3               # 最多3次尝试
```

**参数含义**：
- **search_resolution**：搜索步长，越小越精确但越慢
- **timeout**：如果50毫秒内找不到解就放弃
- **attempts**：允许尝试3次（从不同起点搜索）

**KDL 是什么？**
- **Kinematics and Dynamics Library**
- 一个数学库，用于计算机器人运动学
- 使用数值方法求解 IK（逆向运动学）

---

## 启动流程

### 🚀 运行 `demo.launch.py` 时发生什么？

**步骤 1：加载配置**
```
读取 URDF → 读取 SRDF → 读取 kinematics.yaml → 读取 ros2_controllers.yaml
```

**步骤 2：启动 robot_state_publisher**
```
作用：发布机器人 TF 树
输入：URDF 文件 + /joint_states
输出：/tf 和 /tf_static
```

**步骤 3：启动 ros2_control_node**
```
加载硬件插件：g1_control_cpp/G1ArmSDK
连接机器人：订阅 /lowstate，发布 /arm_sdk
状态：等待机器人数据...
```

**步骤 4：启动控制器**
```
spawner joint_state_broadcaster
  → 开始发布 /joint_states

spawner dual_arm_controller
  → 提供 /dual_arm_controller/follow_joint_trajectory action
```

**步骤 5：启动 move_group**
```
加载运动学求解器（KDL）
加载规划器（OMPL, CHOMP, STOMP, Pilz）
连接控制器：dual_arm_controller
提供服务：
  - /compute_ik：计算逆运动学
  - /plan_kinematic_path：规划路径
  - /execute_trajectory：执行轨迹
```

**步骤 6：启动 RViz**
```
加载 moveit.rviz 配置
显示机器人模型
提供交互式工具（拖拽手臂、规划路径等）
```

---

## 数据流向

### 📊 完整的数据流

```
┌─────────────────┐
│  真实 G1 机器人  │
│  发送关节状态    │
└────────┬────────┘
         │ /lowstate (1000+ Hz)
         ↓
┌─────────────────────────┐
│  G1ArmSDK               │
│  (硬件接口插件)          │
│  - 读取 /lowstate       │
│  - 转换格式             │
└────────┬────────────────┘
         │ 提供 state interfaces
         ↓
┌─────────────────────────┐
│  controller_manager     │
│  - 管理所有控制器       │
└────────┬────────────────┘
         │
         ├─► joint_state_broadcaster
         │   └─► 发布 /joint_states (200 Hz)
         │           │
         │           ↓
         │   ┌───────────────────┐
         │   │ robot_state_pub   │
         │   │ 发布 TF 树        │
         │   └───────┬───────────┘
         │           │
         │           ↓ /tf
         │   ┌───────────────────┐
         │   │  move_group       │
         │   │  - 运动规划       │
         │   │  - IK 求解        │
         │   └───────┬───────────┘
         │           │
         │           ↓ 规划的轨迹
         │   ┌───────────────────┐
         │   │  RViz             │
         │   │  可视化界面       │
         │   └───────────────────┘
         │
         └─► dual_arm_controller
             - 接收轨迹目标
             - 插值生成路径点
             - 发送位置指令
             └─► 提供 command interfaces
                     │
                     ↓
             ┌──────────────┐
             │  G1ArmSDK    │
             │  写入指令     │
             └──────┬───────┘
                    │ /arm_sdk
                    ↓
             ┌──────────────┐
             │ 真实 G1 机器人│
             │ 执行动作      │
             └──────────────┘
```

### 🔄 用户命令示例流程

**场景**：用户在 RViz 中拖拽左手到新位置

1. **RViz**：用户交互 → 目标位姿 `(x, y, z, roll, pitch, yaw)`

2. **move_group**：
   ```
   收到规划请求
   → 调用 IK 求解器：目标位姿 → 关节角度
   → 调用路径规划器：当前位置 → 目标位置
   → 生成轨迹：时间序列的关节角度
   ```

3. **dual_arm_controller**：
   ```
   收到轨迹
   → 插值生成密集路径点（200 Hz）
   → 每5ms发送一个位置指令
   ```

4. **G1ArmSDK**：
   ```
   接收位置指令
   → 打包成 unitree_hg::msg::LowCmd
   → 发布到 /arm_sdk
   ```

5. **真实机器人**：
   ```
   接收 /arm_sdk
   → 执行低层控制
   → 发布新的 /lowstate
   → 循环反馈
   ```

---

## 常见问题

### ❓ 为什么会出现 `/lowstate timed out` 警告？

**原因**：G1ArmSDK 在等待机器人数据，但没收到

**可能的问题**：
1. **机器人没开机** 或 **SDK 程序没运行**
2. **QoS 不匹配**：
   ```cpp
   // 发布者用 RELIABLE
   // 订阅者用 BEST_EFFORT
   // → 无法通信
   ```
3. **话题名称错误**：检查是 `/lowstate` 还是其他

**解决方法**：
```bash
# 检查话题
ros2 topic list

# 查看发布者和订阅者
ros2 topic info /lowstate --verbose

# 查看 QoS 设置
# Publisher 和 Subscriber 的 Reliability 必须兼容：
# RELIABLE ↔ RELIABLE ✅
# BEST_EFFORT ↔ BEST_EFFORT ✅
# RELIABLE ↔ BEST_EFFORT ❌
```

---

### ❓ 为什么 RViz 中机器人显示错误或不显示？

**原因 1**：TF 树不完整
```bash
# 查看 TF 树
ros2 run tf2_tools view_frames

# 检查是否有 floating_base_joint 的 TF
ros2 topic echo /tf --once
```

**原因 2**：`/joint_states` 没有数据
```bash
# 检查频率
ros2 topic hz /joint_states

# 查看内容
ros2 topic echo /joint_states --once
```

**原因 3**：关节状态包含 NaN
```
[move_group] [WARN]: The complete state of the robot is not yet known. Missing ...
```
- 表示某些关节的数据缺失
- 检查 `G1ArmSDK` 是否正确读取所有关节

---

### ❓ floating_base_joint 是什么？为什么重要？

**定义**：
```xml
<joint name="floating_base_joint" type="floating">
  <parent link="odom"/>
  <child link="pelvis"/>
</joint>
```

**作用**：
- G1 是**人形机器人**，不是固定在地上的机械臂
- `floating` 表示6自由度：3个位置 + 3个姿态
- 允许机器人在空间中移动

**问题**：
- MoveIt2 需要知道 `odom → pelvis` 的变换
- 当前可能缺少发布这个 TF 的节点

**解决**：
```bash
# 方案 1：发布静态 TF（机器人站立不动）
ros2 run tf2_ros static_transform_publisher 0 0 0 0 0 0 odom pelvis

# 方案 2：修改 URDF，使用 fixed joint（简化为固定）
<joint name="floating_base_joint" type="fixed">
  <parent link="odom"/>
  <child link="pelvis"/>
</joint>
```

---

### ❓ 如何测试 MoveIt2 是否正常工作？

**步骤 1**：启动系统
```bash
cd /home/ntu/g1ws/unitree_ros2
source setup.sh
cd g1arm
source install/setup.bash
ros2 launch g1_moveit_config demo.launch.py
```

**步骤 2**：检查节点
```bash
ros2 node list
# 应该看到：
# /controller_manager
# /joint_state_broadcaster
# /move_group
# /robot_state_publisher
```

**步骤 3**：检查话题
```bash
# 关节状态
ros2 topic hz /joint_states
# 应该有 ~200 Hz

# 控制器
ros2 topic list | grep dual_arm
# /dual_arm_controller/follow_joint_trajectory/_action/...
```

**步骤 4**：RViz 交互测试
1. 在 RViz 左侧找到 "MotionPlanning" 面板
2. 拖拽交互式标记（球形手柄）
3. 点击 "Plan" 按钮
4. 如果出现轨迹线 → IK 和规划成功 ✅

**步骤 5**：命令行测试（Python）
```python
import rclpy
from moveit_msgs.srv import GetPositionIK

# 请求 IK 服务
# 如果返回有效解 → 运动学正常
```

---

## 🎯 总结

### MoveIt2 系统的5个核心部分

1. **机器人模型**（URDF + SRDF）
   - 物理结构 + 语义信息

2. **硬件接口**（ros2_control + G1ArmSDK）
   - 连接真实机器人和 ROS2

3. **控制器**（dual_arm_controller）
   - 接收轨迹、执行动作

4. **运动学求解器**（KDL）
   - 位置 ↔ 关节角度 转换

5. **规划器**（move_group）
   - 计算安全路径、避障

### 关键数据流

```
用户命令 
  → move_group (规划) 
  → dual_arm_controller (执行) 
  → G1ArmSDK (通信) 
  → 真实机器人
```

### 当前问题

⚠️ **主要问题**：`/lowstate timed out`
- 硬件接口没有收到机器人数据
- 导致整个系统无法工作

⚠️ **次要问题**：`floating_base_joint` TF 缺失
- RViz 显示可能不正确
- MoveIt2 规划可能受影响

---

## 📚 学习建议

1. **先玩 RViz**：
   - 启动 demo.launch.py（即使有警告）
   - 看看界面、拖拽手臂、熟悉操作

2. **理解数据流**：
   - 用 `ros2 topic list` 看所有话题
   - 用 `ros2 topic echo` 看数据内容
   - 用 `rqt_graph` 看节点连接图

3. **修改配置**：
   - 尝试改 `ros2_controllers.yaml` 的参数
   - 看看不同的 `goal_time` 容差效果

4. **编写测试代码**：
   - 学习 MoveIt2 Python API
   - 写简单的"移动到目标位置"脚本

---

**下一步**：先解决 `/lowstate` timeout 问题，让硬件接口正常工作！
