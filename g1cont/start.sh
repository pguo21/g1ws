#!/bin/bash
# G1 MoveIt2 快速启动脚本

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

# 颜色定义
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BLUE}========================================${NC}"
echo -e "${BLUE}  G1 MoveIt2 控制系统${NC}"
echo -e "${BLUE}========================================${NC}"
echo ""

# 检查是否已编译
if [ ! -d "install" ]; then
    echo -e "${YELLOW}首次运行，开始编译...${NC}"
    colcon build --symlink-install
fi

# Source环境
echo -e "${GREEN}加载ROS2环境...${NC}"
source /home/ntu/g1ws/unitree_ros2/setup.sh

echo ""
echo -e "${BLUE}选择启动模式:${NC}"
echo "  1) 完整系统 (MoveIt2 + RViz + G1控制器)"
echo "  2) 仅演示模式 (MoveIt2 + RViz, 无真实机器人)"
echo "  3) 仅MoveGroup (运动规划节点)"
echo "  4) 仅G1控制器 (需要先启动MoveGroup)"
echo ""
read -p "请选择 [1-4]: " choice

case $choice in
    1)
        echo -e "${GREEN}启动完整系统...${NC}"
        ros2 launch g1_moveit_config moveit_g1.launch.py
        ;;
    2)
        echo -e "${GREEN}启动演示模式...${NC}"
        ros2 launch g1_moveit_config demo.launch.py
        ;;
    3)
        echo -e "${GREEN}启动MoveGroup...${NC}"
        ros2 launch g1_moveit_config move_group.launch.py
        ;;
    4)
        echo -e "${GREEN}启动G1控制器...${NC}"
        ros2 run g1_controller joint_trajectory_controller
        ;;
    *)
        echo -e "${YELLOW}无效选择${NC}"
        exit 1
        ;;
esac
