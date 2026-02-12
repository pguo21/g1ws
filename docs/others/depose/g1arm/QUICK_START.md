# G1 机器人快速使用指南

## 🚀 启动系统

### 1. 启动完整控制系统（MoveIt2 + ros2_control + 真实机器人）

```bash
cd ~/g1ws/unitree_ros2
source setup.sh
ros2 launch g1_moveit_config g1_real_robot.launch.py use_rviz:=true
```

**启动包含:**
- ros2_control_node (G1ArmSDK 硬件接口)
- joint_state_broadcaster
- dual_arm_controller
- MoveIt2 move_group
- robot_state_publisher
- RViz2

---

## 🎮 使用交互式位姿控制

### 2. 在新终端启动交互式节点

```bash
cd ~/g1ws/unitree_ros2/g1arm
source install/setup.bash
ros2 run g1_control_py interactive_pose_control
```

### 3. 可用命令

```
输入命令 > left 0.35 0.25 0.3
# 左臂移动到 (x=0.35m, y=0.25m, z=0.3m)，姿态向下

输入命令 > right 0.35 -0.25 0.3
# 右臂移动到 (x=0.35m, y=-0.25m, z=0.3m)

输入命令 > left 0.35 0.25 0.3 0 0.707 0 0.707
# 左臂移动并指定四元数姿态 (qx, qy, qz, qw)

输入命令 > dual 0.3 0.2 0.3 0.3 -0.2 0.3
# 双臂同时移动 (左臂x y z, 右臂x y z)

输入命令 > home
# 双臂回到初始位置

输入命令 > quit
# 退出程序
```

---

## 📊 系统检查

### 检查控制器状态

```bash
ros2 control list_controllers
```

**应该显示:**
```
joint_state_broadcaster[joint_state_broadcaster/JointStateBroadcaster] active
dual_arm_controller[joint_trajectory_controller/JointTrajectoryController] active
```

### 检查关节状态

```bash
# 查看关节状态频率
ros2 topic hz /joint_states
# 应该是 ~200 Hz

# 查看关节状态内容
ros2 topic echo /joint_states --once
```

### 检查 /lowstate (Unitree SDK)

```bash
# 确认机器人数据正在发布
ros2 topic hz /lowstate
# 应该是 ~1000 Hz

ros2 topic echo /lowstate --once
```

---

## 📐 坐标系说明

- **参考坐标系**: `pelvis` (骨盆)
- **X 轴**: 机器人前方
- **Y 轴**: 机器人左侧
- **Z 轴**: 向上

**安全工作空间建议:**
- X: 0.2 ~ 0.5 m
- Y: -0.4 ~ 0.4 m (左正右负)
- Z: 0.1 ~ 0.6 m

---

## ⚠️ 注意事项

1. **确保 Unitree SDK 运行**  
   `/lowstate` 必须在发布，否则 ros2_control 无法读取关节状态

2. **不要同时运行 lowstate_translator**  
   `lowstate_translator.py` 会与 ros2_control 的 joint_state_broadcaster 冲突

3. **首次移动建议使用小幅度**  
   先测试小的位移，确认系统响应正常

4. **观察 MoveGroup 警告**  
   腿部/手部关节缺失警告可以忽略（我们只控制手臂）

---

## 🐛 故障排除

### 问题: ros2_control_node 无法激活硬件

**解决:**
```bash
# 1. 确认 /lowstate 正在发布
ros2 topic list | grep lowstate

# 2. 检查硬件接口状态
ros2 control list_hardware_components
# 应该显示: G1UpperBody [active]
```

### 问题: MoveIt2 规划成功但机器人不动

**解决:**
```bash
# 1. 确认控制器已激活
ros2 control list_controllers

# 2. 检查轨迹是否发送
ros2 topic echo /dual_arm_controller/joint_trajectory

# 3. 检查 /arm_sdk 是否更新
ros2 topic hz /arm_sdk
# 应该是 200 Hz
```

### 问题: 交互式节点报错 "MoveGroup不可用"

**解决:**
```bash
# 1. 确认 g1_real_robot.launch.py 已启动
ps aux | grep ros2_control_node

# 2. 检查 MoveGroup Action
ros2 action list | grep move_action
# 应该显示: /move_action
```

---

## 📚 更多信息

- 详细控制架构: `CONTROL_ARCHITECTURE.md`
- RViz 配置: `/home/ntu/g1ws/unitree_ros2/g1arm/install/g1_moveit_config/share/g1_moveit_config/config/moveit.rviz`
- 控制器配置: `src/g1_moveit_config/config/ros2_controllers.yaml`

---

**最后更新:** 2025-10-27
