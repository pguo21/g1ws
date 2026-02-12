#!/bin/bash
# 运行 test_ik_functions 的脚本 - 支持完整的交互式输入
# 
# 用法: ./run_test_ik.sh
# 
# 注意: 此脚本需要在已 source 过 install/setup.bash 的终端中运行

# 获取脚本所在目录
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
WS_DIR="$(cd "$SCRIPT_DIR/../../../../../.." && pwd)"

echo "========================================"
echo "  IK Test Functions - Interactive Mode"
echo "========================================"
echo "Workspace: $WS_DIR"

# Source workspace
if [ -f "$WS_DIR/unitree_ros2/setup.sh" ]; then
    source "$WS_DIR/unitree_ros2/setup.sh"
    echo "Sourced: $WS_DIR/unitree_ros2/setup.sh"
else
    echo "ERROR: Cannot find unitree_ros2/setup.sh"
    echo "Please build the workspace first: colcon build"
    exit 1
fi

# 检查是否有 g1_startup.launch.py 在后台运行（加载机器人描述）
# 如果没有，我们需要先启动它或使用参数文件

# 首先检查 robot_description 话题是否存在
echo ""
echo "Checking for robot_description topic..."

if ros2 topic info /robot_description > /dev/null 2>&1; then
    echo "✓ robot_description topic found"
    echo "  Another node is providing robot description."
    echo ""
    echo "Starting test_ik_functions node..."
    echo "========================================"
    echo ""
    
    # 直接运行节点（依赖已发布的 robot_description）
    ros2 run g1_motion test_ik_functions
else
    echo "✗ robot_description topic not found"
    echo ""
    echo "需要先启动 g1_startup 以提供机器人模型，请在另一个终端运行:"
    echo "  ros2 launch g1_startup g1_startup.launch.py use_executor:=false use_controlros:=false use_task:=false use_interface:=false"
    echo ""
    echo "或者使用带参数的 launch 方式:"
    echo "  ros2 launch g1_motion test_ik.launch.py"
    echo ""
    exit 1
fi
