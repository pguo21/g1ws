# G1 MoveIt2 控制系统

完整的MoveIt2 + Unitree G1机器人集成方案。

## 目录结构

```
g1cont/
├── moveit_config/          # MoveIt2配置包
│   ├── config/             # SRDF, YAML配置
│   ├── launch/             # Launch文件
│   └── urdf/               # G1 URDF模型
└── g1_controller/          # G1控制器节点
    └── g1_controller/
        └── joint_trajectory_controller.py  # 接收MoveIt2轨迹
```

## 功能

1. **MoveIt2规划**: 使用MoveIt2进行运动规划
2. **实时控制**: 通过Unitree SDK直接控制G1机器人
3. **RViz可视化**: 在RViz中可视化规划和执行
4. **FollowJointTrajectory**: 标准ROS2 action接口

## 安装依赖

```bash
# MoveIt2 (ROS2 Humble)
sudo apt install ros-humble-moveit

# Unitree SDK2 Python
cd /path/to/unitree_sdk2_python
pip3 install -e .

# 其他依赖
pip3 install numpy pinocchio
```

## 编译

```bash
cd /home/ntu/g1ws/g1cont
colcon build --symlink-install
source install/setup.bash
```

## 使用方法

### 方法1: 完整系统启动（MoveIt2 + RViz + 控制器）

```bash
# 终端1: 启动完整系统
cd /home/ntu/g1ws/g1cont
source install/setup.bash
ros2 launch g1_moveit_config moveit_g1.launch.py
```

这将启动：
- MoveGroup节点（运动规划）
- RViz2（可视化）
- Robot State Publisher
- G1 Joint Trajectory Controller（实际控制）

### 方法2: 仅MoveIt2规划（不连接真实机器人）

```bash
# 仅用于规划和可视化，不发送到真实机器人
ros2 launch g1_moveit_config demo.launch.py
```

### 方法3: 分别启动

```bash
# 终端1: MoveIt2规划
ros2 launch g1_moveit_config move_group.launch.py

# 终端2: RViz
ros2 launch g1_moveit_config moveit_rviz.launch.py

# 终端3: G1控制器
ros2 run g1_controller joint_trajectory_controller
```

## 在RViz中使用

1. 启动系统后，RViz自动打开
2. 在左侧"MotionPlanning"面板中：
   - 选择规划组（如"upper_body"）
   - 使用交互式标记拖动末端执行器
   - 点击"Plan"进行规划
   - 点击"Execute"执行运动（发送到真实机器人）

## Python API使用

### 示例1: 发送简单轨迹

```python
import rclpy
from rclpy.action import ActionClient
from control_msgs.action import FollowJointTrajectory
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint

rclpy.init()
node = rclpy.create_node('trajectory_client')

# 创建action客户端
client = ActionClient(
    node, 
    FollowJointTrajectory,
    'g1_upper_body_controller/follow_joint_trajectory'
)

# 创建轨迹
goal = FollowJointTrajectory.Goal()
goal.trajectory.joint_names = [
    'left_shoulder_pitch_joint',
    'left_shoulder_roll_joint',
    'left_elbow_joint'
]

# 添加轨迹点
point = JointTrajectoryPoint()
point.positions = [0.5, 0.3, -0.5]
point.time_from_start.sec = 2
goal.trajectory.points.append(point)

# 发送目标
client.wait_for_server()
future = client.send_goal_async(goal)
rclpy.spin_until_future_complete(node, future)

node.destroy_node()
rclpy.shutdown()
```

### 示例2: 使用MoveIt2 Python接口

```python
import rclpy
from moveit.planning import MoveItPy
from moveit.core.kinematic_constraints import construct_joint_constraint

rclpy.init()

# 初始化MoveIt
moveit = MoveItPy(node_name="moveit_py_node")
upper_body = moveit.get_planning_component("upper_body")

# 设置关节目标
upper_body.set_start_state_to_current_state()
upper_body.set_goal_state(
    configuration_name="Scanning"  # 预定义姿态
)

# 规划
plan_result = upper_body.plan()

# 执行
if plan_result:
    robot_trajectory = plan_result.trajectory
    moveit.execute(robot_trajectory, controllers=[])

rclpy.shutdown()
```

## 配置文件

### 关节映射 (`joint_trajectory_controller.py`)

```python
JOINT_NAME_TO_ID = {
    'waist_yaw_joint': 9,
    'waist_roll_joint': 10, 
    'waist_pitch_joint': 11,
    'left_shoulder_pitch_joint': 15,
    'left_shoulder_roll_joint': 16,
    'left_shoulder_yaw_joint': 17,
    'left_elbow_joint': 18,
    # ... 等等
}
```

### PD增益调整

在`joint_trajectory_controller.py`中修改：

```python
Kp = [80]*15 + [60, 40, 40, 40, 40, 40, 40, 60, 40, 40, 40, 40, 40, 40]
Kd = [3]*15 + [1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1]
```

### 网络接口

默认使用`eno1`。如需修改，编辑`joint_trajectory_controller.py`:

```python
network_interface = "eth0"  # 或其他接口
```

## 规划组

在SRDF中定义的规划组（`config/g1.srdf`）：

- **upper_body**: 上半身所有关节（腰部+双臂）
- 可根据需要添加：
  - left_arm: 仅左臂
  - right_arm: 仅右臂

## 话题和服务

### 发布的话题

- `/joint_states` (sensor_msgs/JointState): 当前关节状态（100Hz）

### 订阅的Action

- `/g1_upper_body_controller/follow_joint_trajectory` (control_msgs/FollowJointTrajectory): 接收轨迹命令

### MoveIt2话题

- `/move_group/display_planned_path`: 规划的轨迹可视化
- `/move_group/goal_constraints`: 目标约束
- 等等...

## 故障排除

### 1. 无法连接到机器人

**症状**: `Waiting for robot state...` 一直等待

**解决**:
```bash
# 检查网络接口
ifconfig

# 测试网络连通性
ping <robot_ip>

# 修改网络接口名称
# 编辑 joint_trajectory_controller.py 中的 network_interface
```

### 2. MoveIt2规划失败

**症状**: "Planning failed" 或 碰撞

**解决**:
- 检查目标位置是否在工作空间内
- 在RViz中查看碰撞物体
- 调整规划时间: `moveit_config/config/ompl_planning.yaml`

### 3. 轨迹执行不平滑

**症状**: 机器人运动抖动

**解决**:
- 调整PD增益（Kp, Kd）
- 降低控制频率或增加轨迹时间
- 检查网络延迟

### 4. RViz无法显示机器人

**症状**: RViz打开但看不到模型

**解决**:
```bash
# 检查robot_description话题
ros2 topic echo /robot_description

# 检查TF
ros2 run tf2_tools view_frames
```

## 安全注意事项

⚠️ **重要**: 
1. 首次运行时保持安全距离
2. 确保机器人周围无障碍物
3. 准备好急停按钮
4. 先在仿真中测试轨迹
5. 逐步增加运动速度

## 高级功能

### 添加末端执行器

1. 编辑`config/g1.srdf`添加end effector定义
2. 在URDF中定义末端执行器链接
3. 重新运行MoveIt Setup Assistant（可选）

### 自定义规划器

编辑`config/ompl_planning.yaml`选择不同的OMPL规划器：
- RRTConnect（默认，快速）
- RRT*（优化路径）
- PRM（复杂环境）

### 碰撞检测

在`config/g1.srdf`中定义允许碰撞的链接对。

## 开发

### 扩展控制器

`g1_controller/joint_trajectory_controller.py`可以扩展为：
- 添加力控制
- 实现阻抗控制
- 集成手部控制
- 添加安全监控

### 添加传感器

编辑URDF添加相机、IMU等传感器，并在MoveIt配置中启用。

## 参考

- [MoveIt2 Documentation](https://moveit.picknik.ai/humble/index.html)
- [Unitree Robotics](https://www.unitree.com/)
- [ROS2 Humble](https://docs.ros.org/en/humble/)

## 许可证

Apache-2.0

---

**版本**: 1.0.0  
**更新日期**: 2025-10-27
