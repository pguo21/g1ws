# G1机器人交互式位姿控制系统

## 📖 功能说明

这个系统允许你通过命令行实时控制G1机器人的双臂位姿，并在PyBullet中实时可视化。

## 🚀 快速启动

### 方法1: 使用一键启动脚本（推荐）

```bash
cd /home/steve/g1ws/test_pipeline
./run_interactive_control.sh
```

这将自动打开3个终端窗口：
1. **MoveIt2 + PyBullet窗口** - 显示RViz和PyBullet 3D仿真
2. **交互式控制终端** - 输入位姿命令

### 方法2: 手动分步启动

**终端1 - 启动MoveIt2和PyBullet：**
```bash
cd /home/steve/g1ws/unitree_ros2/g1arm
source install/setup.bash
ros2 launch /home/steve/g1ws/test_pipeline/validation_pipeline.launch.py
```

**终端2 - 启动交互式控制（等5秒后）：**
```bash
cd /home/steve/g1ws/unitree_ros2/g1arm
source install/setup.bash
cd /home/steve/g1ws/test_pipeline
python3 g1_validator.py --mode interactive
```

## 🎮 交互式命令

### 基本命令格式

#### 1. 控制左臂
```bash
left <x> <y> <z> [qx qy qz qw]
```
- `x y z`: 末端位置 (米，相对于pelvis坐标系)
- `qx qy qz qw`: 末端姿态四元数（可选，默认 [0,0,0,1]）

**示例：**
```bash
left 0.35 0.25 0.3                    # 左臂移动到指定位置
left 0.4 0.2 0.4 0 0.707 0 0.707      # 左臂移动并旋转90度
```

#### 2. 控制右臂
```bash
right <x> <y> <z> [qx qy qz qw]
```

**示例：**
```bash
right 0.35 -0.25 0.3                  # 右臂移动到指定位置
right 0.4 -0.2 0.4 0 0 0.707 0.707    # 右臂移动并旋转
```

#### 3. 双臂同时控制
```bash
dual <lx> <ly> <lz> <rx> <ry> <rz>
```
- `lx ly lz`: 左臂末端位置
- `rx ry rz`: 右臂末端位置

**示例：**
```bash
dual 0.3 0.2 0.3 0.3 -0.2 0.3         # 双臂对称移动
dual 0.4 0.25 0.35 0.4 -0.25 0.25     # 双臂不同高度
```

#### 4. 回到初始位置
```bash
home
```

#### 5. 退出程序
```bash
quit
# 或
exit
# 或按 Ctrl+C
```

## 📊 坐标系说明

### 坐标系：pelvis (机器人骨盆中心)

```
        Z (向上)
        ↑
        |
        |
        O----→ X (向前)
       /
      /
     Y (向左)
```

### 典型工作空间范围

| 方向 | 范围 (m) | 说明 |
|------|----------|------|
| X (前后) | 0.2 ~ 0.5 | 向前为正 |
| Y (左右) | -0.4 ~ 0.4 | 左正右负 |
| Z (上下) | 0.2 ~ 0.6 | 向上为正 |

### 推荐测试位姿

```bash
# 初始位置（安全）
left 0.2 0.2 0.3
right 0.2 -0.2 0.3

# 前伸姿态
left 0.35 0.25 0.3
right 0.35 -0.25 0.3

# 高位姿态
left 0.3 0.2 0.5
right 0.3 -0.2 0.5

# 双臂前伸
dual 0.4 0.2 0.3 0.4 -0.2 0.3
```

## 🎯 使用示例

### 示例1: 简单左右臂测试
```bash
📍 输入命令 > left 0.35 0.25 0.3
🦾 左臂目标位姿: pos=(0.350, 0.250, 0.300), quat=(0.000, 0.000, 0.000, 1.000)
✅ 左臂命令已发送，正在执行...

📍 输入命令 > right 0.35 -0.25 0.3
🦾 右臂目标位姿: pos=(0.350, -0.250, 0.300), quat=(0.000, 0.000, 0.000, 1.000)
✅ 右臂命令已发送，正在执行...
```

### 示例2: 双臂协同动作
```bash
📍 输入命令 > dual 0.3 0.2 0.4 0.3 -0.2 0.4
🦾🦾 双臂目标位姿:
   左臂: (0.300, 0.200, 0.400)
   右臂: (0.300, -0.200, 0.400)
✅ 双臂命令已发送，正在执行...
```

### 示例3: 带姿态的复杂动作
```bash
📍 输入命令 > left 0.4 0.2 0.35 0 0.707 0 0.707
🦾 左臂目标位姿: pos=(0.400, 0.200, 0.350), quat=(0.000, 0.707, 0.000, 0.707)
✅ 左臂命令已发送，正在执行...
```

## 🔧 高级功能

### 四元数姿态说明

四元数 `[qx, qy, qz, qw]` 表示末端执行器的姿态：

- `[0, 0, 0, 1]` - 默认姿态（手爪向下）
- `[0, 0.707, 0, 0.707]` - 绕Y轴旋转90度
- `[0.707, 0, 0, 0.707]` - 绕X轴旋转90度

**推荐工具：** 使用在线四元数计算器生成姿态
- https://quaternions.online/

### 异步执行

所有命令都是**异步执行**的，这意味着：
- ✅ 可以连续输入多个命令
- ✅ 不需要等待上一个命令完成
- ✅ PyBullet会实时显示规划和执行过程

## 📝 注意事项

### ⚠️ 安全提示

1. **工作空间限制**
   - 不要发送超出机器人工作空间的位姿
   - 超出范围会导致IK求解失败

2. **碰撞检测**
   - MoveIt2会自动进行碰撞检测
   - 如果检测到碰撞，规划会失败

3. **奇异点**
   - 避免将手臂移动到关节奇异位置
   - 如果规划失败，尝试调整目标位姿

### 🐛 故障排除

**问题1: 命令无响应**
```bash
# 检查MoveIt2是否正在运行
ros2 node list | grep move_group

# 检查控制器状态
ros2 control list_controllers
```

**问题2: 规划失败**
- 检查目标位姿是否在工作空间内
- 尝试增加规划时间或尝试次数（在代码中调整）
- 确认起始位姿有效

**问题3: PyBullet不显示运动**
- 确认PyBullet窗口已打开
- 检查日志中的 "🔄 PyBullet已更新" 消息
- 重启整个系统

## 📊 系统监控

### 查看日志
```bash
# 查看详细日志
tail -f /home/steve/g1ws/test_pipeline/pipeline_validation.log
```

### 监控关节状态
```bash
# 在新终端中
source /home/steve/g1ws/unitree_ros2/g1arm/install/setup.bash
ros2 topic echo /joint_states
```

### 查看MoveIt轨迹
```bash
ros2 topic echo /display_planned_path
```

## 🔄 模式切换

### 自动测试模式（默认）
```bash
python3 g1_validator.py --mode test
# 或直接运行
python3 g1_validator.py
```

### 交互式控制模式
```bash
python3 g1_validator.py --mode interactive
```

## 📚 相关文件

- `g1_validator.py` - 主程序
- `validation_pipeline.launch.py` - MoveIt2启动文件
- `run_interactive_control.sh` - 一键启动脚本
- `pipeline_validation.log` - 运行日志

## 🎓 进阶使用

### 自定义规划参数

编辑 `g1_validator.py` 中的 `send_pose_goal` 函数：

```python
request.num_planning_attempts = 10        # 规划尝试次数
request.allowed_planning_time = 10.0      # 规划超时时间(秒)
request.max_velocity_scaling_factor = 0.8  # 速度缩放
request.max_acceleration_scaling_factor = 0.8  # 加速度缩放
```

### 录制轨迹

可以在交互模式中记录输入的命令序列，用于后续回放：

```bash
# 记录到文件
script -c "python3 g1_validator.py --mode interactive" trajectory_log.txt
```

## 💡 提示和技巧

1. **平滑运动**：连续发送小幅度位姿变化
2. **对称动作**：使用 `dual` 命令保持双臂对称
3. **实验位姿**：先用小范围测试，确认安全后再扩大
4. **观察PyBullet**：始终注意PyBullet窗口的反馈

## 🤝 贡献

如有问题或建议，请联系开发者。

---

**最后更新**: 2025-10-20
**版本**: 1.0.0
