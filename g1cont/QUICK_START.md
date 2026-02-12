# G1 MoveIt2 快速使用指南

## 🚀 快速开始

### 方式1: 使用启动脚本（推荐）

```bash
cd /home/ntu/g1ws/g1cont
./start.sh
```

然后按提示选择模式。

### 方式2: 手动启动完整系统

```bash
cd /home/ntu/g1ws/g1cont
source /opt/ros/humble/setup.bash
source install/setup.bash
ros2 launch g1_moveit_config moveit_g1.launch.py
```

## 📋 启动模式说明

### 模式1: 完整系统（推荐用于实际控制）
- **启动**: `ros2 launch g1_moveit_config moveit_g1.launch.py`
- **包含**: MoveIt2 + RViz + G1控制器
- **用途**: 规划并执行到真实机器人

### 模式2: 演示模式（用于学习和测试规划）
- **启动**: `ros2 launch g1_moveit_config demo.launch.py`
- **包含**: MoveIt2 + RViz（模拟）
- **用途**: 仅规划，不发送到真实机器人

### 模式3: 仅MoveGroup
- **启动**: `ros2 launch g1_moveit_config move_group.launch.py`
- **用途**: 单独运行规划节点

### 模式4: 仅G1控制器
- **启动**: `ros2 run g1_controller joint_trajectory_controller`
- **前提**: 需要先启动MoveGroup
- **用途**: 单独运行硬件接口

## 🧪 测试系统

### 测试1: 检查系统状态

```bash
# 终端1: 启动系统
cd /home/ntu/g1ws/g1cont
source install/setup.bash
ros2 launch g1_moveit_config moveit_g1.launch.py

# 终端2: 检查话题
ros2 topic list

# 应该看到：
# /joint_states
# /g1_upper_body_controller/follow_joint_trajectory/...
# /move_group/...

# 检查joint states
ros2 topic echo /joint_states
```

### 测试2: 发送测试轨迹

```bash
# 终端1: 保持系统运行

# 终端2: 运行测试
cd /home/ntu/g1ws/g1cont
source install/setup.bash
ros2 run g1_controller test_trajectory

# 按提示选择测试:
# 1 = 左臂运动
# 2 = 右臂运动
# 3 = 腰部运动
```

### 测试3: 在RViz中规划

1. 系统启动后，RViz自动打开
2. 左侧找到"MotionPlanning"面板
3. 在"Planning"标签:
   - 选择规划组："upper_body"
   - 拖动交互式标记到目标位置
   - 点击"Plan"查看规划
   - 点击"Execute"发送到机器人

## 🔧 配置说明

### 网络接口配置

如果你的网络接口不是`eno1`：

```bash
# 查看网络接口
ifconfig

# 编辑控制器
nano g1_controller/g1_controller/joint_trajectory_controller.py

# 找到并修改:
network_interface = "你的接口名"  # 例如 "eth0", "enp3s0"
```

### PD增益调整

编辑`g1_controller/g1_controller/joint_trajectory_controller.py`:

```python
# 位置增益
Kp = [80]*15 + [60, 40, 40, 40, 40, 40, 40, 60, 40, 40, 40, 40, 40, 40]

# 速度增益  
Kd = [3]*15 + [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]
```

调整后重新编译：
```bash
cd /home/ntu/g1ws/g1cont
colcon build --symlink-install --packages-select g1_controller
```

## 📝 常用命令

```bash
# 查看所有节点
ros2 node list

# 查看所有话题
ros2 topic list

# 查看特定话题
ros2 topic echo /joint_states

# 查看action列表
ros2 action list

# 查看MoveIt规划器
ros2 param list /move_group

# 重新编译
cd /home/ntu/g1ws/g1cont
colcon build --symlink-install

# 清理编译
rm -rf build install log
colcon build --symlink-install
```

## ⚠️ 故障排除

### 问题1: "Waiting for robot state..." 一直等待

**原因**: 无法连接到G1机器人

**解决**:
1. 检查网络连接：`ping <robot_ip>`
2. 检查网络接口名称
3. 确保机器人开机并连接

### 问题2: "Action服务器未响应"

**原因**: G1控制器未启动

**解决**:
```bash
# 检查控制器是否运行
ros2 node list | grep trajectory

# 如果没有，启动它
ros2 run g1_controller joint_trajectory_controller
```

### 问题3: RViz无法显示机器人

**原因**: robot_description未发布

**解决**:
```bash
# 检查robot_description
ros2 topic list | grep robot_description

# 重启系统
```

### 问题4: 规划总是失败

**原因**: 
- 目标超出工作空间
- 有碰撞
- 规划时间不够

**解决**:
1. 在RViz中检查目标位置
2. 查看碰撞物体
3. 增加规划时间：编辑`config/ompl_planning.yaml`

### 问题5: 轨迹执行抖动

**原因**: PD增益不合适或网络延迟

**解决**:
1. 降低Kp和Kd值
2. 检查网络延迟
3. 增加轨迹执行时间

## 🎯 下一步

1. **学习MoveIt2 API**: 查看`/home/ntu/g1ws/g1cont/README.md`
2. **编写自己的规划脚本**: 参考Python API示例
3. **调整规划参数**: 编辑OMPL配置
4. **添加约束**: 学习使用路径约束和方向约束
5. **集成传感器**: 添加感知功能

## 📚 更多资源

- [完整README](./README.md)
- [MoveIt2文档](https://moveit.picknik.ai/humble/)
- [Unitree文档](https://support.unitree.com/)

---

**提示**: 首次使用时建议先在演示模式下熟悉界面，然后再连接真实机器人。

**安全**: 确保机器人周围无障碍物，准备好急停！
