# G1机器人交互式控制系统

## 📁 目录结构

```
test_pipeline/
├── README.md                          # 本文件
├── QUICKSTART.md                      # 快速入门指南
├── INTERACTIVE_CONTROL_README.md      # 完整使用文档
│
├── g1_validator.py                    # 主程序（验证器 + 交互式控制）
├── validation_pipeline.launch.py      # MoveIt2启动配置
├── run_interactive_control.sh         # 一键启动脚本
│
└── cyclonedds.xml                     # DDS网络配置
```

## 🚀 快速开始

一键启动交互式控制系统：

```bash
./run_interactive_control.sh
```

这将打开两个终端窗口：
1. **MoveIt2 + PyBullet** - 可视化界面
2. **Interactive Control** - 命令输入终端

## 📖 使用说明

### 自动测试模式（验证pipeline）

```bash
# 在unitree_ros2/g1arm目录
cd /home/steve/g1ws/unitree_ros2/g1arm
source install/setup.bash

# 启动MoveIt2
ros2 launch /home/steve/g1ws/test_pipeline/validation_pipeline.launch.py

# 在另一个终端运行测试
cd /home/steve/g1ws/test_pipeline
python3 g1_validator.py --mode test
```

### 交互式控制模式（实时输入位姿）

```bash
# 使用一键启动脚本（推荐）
./run_interactive_control.sh

# 或手动启动
# Terminal 1: 启动MoveIt2
cd /home/steve/g1ws/unitree_ros2/g1arm && source install/setup.bash
ros2 launch /home/steve/g1ws/test_pipeline/validation_pipeline.launch.py

# Terminal 2: 启动交互式控制（等待5秒）
cd /home/steve/g1ws/unitree_ros2/g1arm && source install/setup.bash
cd /home/steve/g1ws/test_pipeline
python3 g1_validator.py --mode interactive
```

## 🎮 交互式命令

在交互式终端中输入命令控制机器人：

| 命令 | 格式 | 示例 |
|------|------|------|
| 左臂 | `left x y z [qx qy qz qw]` | `left 0.35 0.25 0.3` |
| 右臂 | `right x y z [qx qy qz qw]` | `right 0.35 -0.25 0.3` |
| 双臂 | `dual lx ly lz rx ry rz` | `dual 0.3 0.2 0.3 0.3 -0.2 0.3` |
| 初始位置 | `home` | `home` |
| 退出 | `quit` / `exit` | `quit` |

left 1.0 0.5 0.5
right 1.0 0.5 0.5

## 📚 详细文档

- **快速入门**: [QUICKSTART.md](QUICKSTART.md)
- **完整文档**: [INTERACTIVE_CONTROL_README.md](INTERACTIVE_CONTROL_README.md)

## 🔧 文件说明

### `g1_validator.py`
主程序，包含两个模式：
- **test模式**: 自动运行预设测试场景，验证MoveIt2→Controller→PyBullet完整pipeline
- **interactive模式**: 交互式命令行，实时接收位姿目标并控制机器人

### `validation_pipeline.launch.py`
ROS2启动文件，包含：
- MoveIt2 move_group节点
- RViz可视化
- ros2_control控制器管理器
- 机器人描述发布

### `run_interactive_control.sh`
一键启动脚本，自动打开多个gnome-terminal窗口并启动所需组件

### `cyclonedds.xml`
CycloneDDS配置文件，限制网络接口为localhost（离线模式）

## 💡 工作原理

```
用户输入位姿
    ↓
g1_validator.py (interactive mode)
    ↓
发送目标到 MoveIt2 (/move_action)
    ↓
MoveIt2规划轨迹
    ↓
发送到 ros2_control (dual_arm_controller)
    ↓
控制器执行轨迹
    ↓
发布关节状态 (/joint_states)
    ↓
g1_validator.py 接收状态
    ↓
更新 PyBullet 可视化
```

## 🐛 故障排除

### 问题：gnome-terminal不启动
**解决**：手动分步启动（见上方"手动启动"部分）

### 问题：命令无响应
```bash
# 检查MoveIt2节点
ros2 node list | grep move_group

# 检查控制器
ros2 control list_controllers
```

### 问题：PyBullet不显示运动
- 确认PyBullet窗口已打开
- 检查终端日志中的 "🔄 PyBullet已更新" 消息
- 重启系统

## 📊 日志文件

运行时会生成以下日志文件（在test_pipeline目录）：
- `pipeline_validation.log` - 运行日志
- `pipeline_validation_report.txt` - 测试报告

这些文件会在每次运行时重新生成。

## ✅ 系统要求

- ROS2 Humble
- MoveIt2
- PyBullet
- Python 3.10+
- gnome-terminal（用于一键启动脚本）

## 🎓 进阶使用

### 自定义规划参数

编辑 `g1_validator.py` 中的参数：
- 规划尝试次数
- 规划超时时间
- 速度/加速度缩放因子

### 查看实时状态

```bash
# 关节状态
ros2 topic echo /joint_states

# MoveIt规划轨迹
ros2 topic echo /display_planned_path

# 控制器命令
ros2 topic echo /dual_arm_controller/joint_trajectory
```

## 🤝 贡献

如有问题或建议，请创建issue。

---

**版本**: 1.0.0  
**最后更新**: 2025-10-20  
**作者**: GitHub Copilot
