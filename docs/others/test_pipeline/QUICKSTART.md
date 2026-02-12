# G1机器人交互式控制系统 - 快速开始

## 🎯 完成的功能

✅ **三终端架构**：
1. **Terminal 1**: MoveIt2 + ros2_control + RViz （自动启动）
2. **Terminal 2**: PyBullet 3D可视化 （自动启动）
3. **Terminal 3**: 交互式位姿控制终端 （手动输入）

✅ **交互式命令系统**：
- `left <x> <y> <z> [qx qy qz qw]` - 控制左臂
- `right <x> <y> <z> [qx qy qz qw]` - 控制右臂  
- `dual <lx ly lz> <rx ry rz>` - 双臂同时控制
- `home` - 回到初始位置
- `quit` - 退出

✅ **实时可视化**：
- PyBullet实时显示机器人运动
- RViz显示MoveIt2规划轨迹

## 🚀 一键启动

```bash
cd /home/steve/g1ws/test_pipeline
./run_interactive_control.sh
```

这将自动打开两个gnome-terminal窗口：
1. **MoveIt2 + PyBullet** - 后台系统和可视化
2. **Interactive Control** - 交互式命令输入

## 📝 使用示例

启动后，在交互式终端中输入：

```bash
# 左臂移动到前方
📍 输入命令 > left 0.35 0.25 0.3

# 右臂移动到前方
📍 输入命令 > right 0.35 -0.25 0.3

# 双臂同时抬高
📍 输入命令 > dual 0.3 0.2 0.5 0.3 -0.2 0.5

# 回到初始位置
📍 输入命令 > home

# 退出
📍 输入命令 > quit
```

## 📁 相关文件

| 文件 | 说明 |
|------|------|
| `g1_validator.py` | 主程序（已修改，支持交互模式） |
| `run_interactive_control.sh` | 一键启动脚本 |
| `INTERACTIVE_CONTROL_README.md` | 完整使用文档 |
| `test_interactive.sh` | 功能测试脚本 |
| `validation_pipeline.launch.py` | MoveIt2启动配置 |

## 🔧 手动启动（如果需要）

如果自动启动脚本不工作，可以手动分步启动：

**Terminal 1 - MoveIt2和PyBullet：**
```bash
cd /home/steve/g1ws/unitree_ros2/g1arm
source install/setup.bash
ros2 launch /home/steve/g1ws/test_pipeline/validation_pipeline.launch.py
```

**Terminal 2 - 交互式控制（等待5秒）：**
```bash
cd /home/steve/g1ws/unitree_ros2/g1arm
source install/setup.bash
cd /home/steve/g1ws/test_pipeline
python3 g1_validator.py --mode interactive
```

## 🎮 命令格式说明

### 位置坐标 (x, y, z)
- 单位：米 (m)
- 坐标系：pelvis（机器人骨盆中心）
- X轴：前后方向（前为正）
- Y轴：左右方向（左为正）
- Z轴：上下方向（上为正）

### 推荐工作范围
- X: 0.2 ~ 0.5 m
- Y: -0.4 ~ 0.4 m
- Z: 0.2 ~ 0.6 m

### 四元数姿态 (qx, qy, qz, qw)
- 可选参数，默认 `[0, 0, 0, 1]`（手爪向下）
- 用于控制末端执行器的朝向

## 💡 使用技巧

1. **逐步测试**：先用小范围位姿测试，确认安全
2. **观察PyBullet**：始终注意PyBullet窗口的实时反馈
3. **异步执行**：命令是异步的，可以连续快速输入
4. **对称动作**：使用`dual`命令让双臂保持对称

## 🐛 故障排除

### 问题1: gnome-terminal不启动
- 检查是否安装了gnome-terminal
- 尝试手动分步启动

### 问题2: 命令无响应
```bash
# 检查MoveIt2
ros2 node list | grep move_group

# 检查控制器
ros2 control list_controllers
```

### 问题3: PyBullet不显示
- 确认PyBullet窗口已打开
- 查看日志：`tail -f pipeline_validation.log`

## 📚 完整文档

详细使用说明请查看：[INTERACTIVE_CONTROL_README.md](INTERACTIVE_CONTROL_README.md)

## ✅ 验证清单

启动系统后，确认以下内容：

- [ ] PyBullet窗口已打开并显示机器人
- [ ] RViz窗口已打开
- [ ] 交互式终端显示命令提示符 `📍 输入命令 >`
- [ ] 输入`home`命令后机器人移动
- [ ] PyBullet中能看到机器人运动

## 🎉 开始使用

一切就绪！运行启动脚本开始控制机器人：

```bash
./run_interactive_control.sh
```

在交互式终端中输入命令，观察PyBullet窗口中的机器人实时响应！

---

**提示**：按 `Ctrl+C` 可以关闭各个终端窗口
