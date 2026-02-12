#!/bin/bash

# G1机器人交互式控制启动脚本
# 启动三个终端窗口：
# 1. MoveIt2 + PyBullet (自动测试模式，会开PyBullet窗口)
# 2. 交互式位姿控制终端

echo "=========================================="
echo "🤖 启动G1机器人交互式控制系统"
echo "=========================================="

# 检查是否在正确的目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

# ROS2工作空间路径
ROS_WS="/home/steve/g1ws/unitree_ros2/g1arm"

echo ""
echo "📋 启动顺序："
echo "  1️⃣  MoveIt2 + ros2_control + PyBullet可视化"
echo "  2️⃣  等待5秒让系统稳定..."
echo "  3️⃣  交互式位姿控制终端"
echo ""

# 1. 启动MoveIt2 + PyBullet (在新终端)
echo "🚀 启动MoveIt2和PyBullet可视化..."
gnome-terminal --title="G1 MoveIt2 + PyBullet" -- bash -c "
    cd $ROS_WS && \
    source install/setup.bash && \
    echo '========================================' && \
    echo '🎨 MoveIt2 + PyBullet 可视化窗口' && \
    echo '========================================' && \
    echo '' && \
    echo '此窗口将显示:' && \
    echo '  • RViz2 - MoveIt2规划可视化' && \
    echo '  • PyBullet - 机器人3D仿真' && \
    echo '' && \
    echo '⏳ 正在启动...' && \
    echo '' && \
    ros2 launch /home/steve/g1ws/test_pipeline/validation_pipeline.launch.py; \
    echo '' && \
    echo '按任意键关闭...' && \
    read
" &

# 等待MoveIt2和PyBullet启动
echo "⏳ 等待MoveIt2和PyBullet启动 (5秒)..."
sleep 5

# 2. 启动交互式控制终端
echo "🎮 启动交互式位姿控制终端..."
gnome-terminal --title="G1 Interactive Control" -- bash -c "
    cd $ROS_WS && \
    source install/setup.bash && \
    cd /home/steve/g1ws/test_pipeline && \
    python3 g1_validator.py --mode interactive; \
    echo '' && \
    echo '按任意键关闭...' && \
    read
" &

sleep 1

echo ""
echo "✅ 所有系统已启动！"
echo ""
echo "📺 终端窗口说明："
echo "  • MoveIt2 + PyBullet 窗口: 显示规划和仿真"
echo "  • Interactive Control 窗口: 输入位姿命令"
echo ""
echo "🎮 在交互式终端中输入命令控制机器人"
echo ""
echo "示例命令:"
echo "  left 0.35 0.25 0.3              - 左臂移动"
echo "  right 0.35 -0.25 0.3            - 右臂移动"
echo "  dual 0.3 0.2 0.3 0.3 -0.2 0.3   - 双臂同时移动"
echo "  home                            - 回到初始位置"
echo "  quit                            - 退出"
echo ""
echo "📖 完整说明请查看交互式终端的帮助信息"
echo ""
echo "按Ctrl+C可关闭此脚本（不影响已启动的终端）"
echo "=========================================="

# 保持脚本运行，用户可以Ctrl+C退出
wait
