#!/bin/bash
# G1 机器人系统诊断脚本

echo "=========================================="
echo "G1 机器人系统诊断"
echo "=========================================="
echo ""

# 颜色定义
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# 检查话题
check_topic() {
    local topic=$1
    local description=$2
    
    if ros2 topic list | grep -q "^${topic}$"; then
        echo -e "${GREEN}✓${NC} ${description} (${topic})"
        
        # 检查消息频率
        timeout 2 ros2 topic hz ${topic} 2>/dev/null | grep "average rate" && echo ""
    else
        echo -e "${RED}✗${NC} ${description} (${topic}) - 话题不存在"
    fi
}

# 检查节点
check_node() {
    local node=$1
    local description=$2
    
    if ros2 node list | grep -q "${node}"; then
        echo -e "${GREEN}✓${NC} ${description} (${node})"
    else
        echo -e "${RED}✗${NC} ${description} (${node}) - 节点未运行"
    fi
}

# 检查控制器
check_controller() {
    local controller=$1
    local description=$2
    
    if ros2 control list_controllers 2>/dev/null | grep -q "${controller}.*active"; then
        echo -e "${GREEN}✓${NC} ${description} (${controller}) - active"
    elif ros2 control list_controllers 2>/dev/null | grep -q "${controller}"; then
        echo -e "${YELLOW}⚠${NC} ${description} (${controller}) - 存在但未激活"
    else
        echo -e "${RED}✗${NC} ${description} (${controller}) - 未找到"
    fi
}

echo "1. 检查关键话题"
echo "-----------------------------------"
check_topic "/lowstate" "机器人状态 (Unitree SDK)"
check_topic "/arm_sdk" "机器人命令 (Unitree SDK)"
check_topic "/joint_states" "关节状态"
check_topic "/tf" "TF 变换"
check_topic "/tf_static" "静态 TF 变换"
echo ""

echo "2. 检查关键节点"
echo "-----------------------------------"
check_node "robot_state_publisher" "Robot State Publisher"
check_node "ros2_control_node" "ros2_control 节点"
check_node "move_group" "MoveIt Move Group"
check_node "rviz2" "RViz 可视化"
echo ""

echo "3. 检查控制器状态"
echo "-----------------------------------"
if ! ros2 control list_controllers &>/dev/null; then
    echo -e "${RED}✗${NC} controller_manager 未运行"
else
    check_controller "joint_state_broadcaster" "关节状态广播器"
    check_controller "dual_arm_controller" "双臂控制器"
fi
echo ""

echo "4. 检查 TF 树"
echo "-----------------------------------"
if command -v ros2 run tf2_tools view_frames.py &> /dev/null; then
    echo "生成 TF 树图..."
    timeout 5 ros2 run tf2_tools view_frames.py 2>/dev/null
    if [ -f "frames.pdf" ]; then
        echo -e "${GREEN}✓${NC} TF 树已生成: frames.pdf"
    else
        echo -e "${YELLOW}⚠${NC} TF 树生成超时或失败"
    fi
else
    echo -e "${YELLOW}⚠${NC} tf2_tools 未安装，跳过 TF 树可视化"
fi
echo ""

echo "5. 快速测试建议"
echo "-----------------------------------"
echo "• 测试 /lowstate 数据:"
echo "  ros2 topic echo /lowstate --once"
echo ""
echo "• 查看关节状态:"
echo "  ros2 topic echo /joint_states --once"
echo ""
echo "• 查看控制器详情:"
echo "  ros2 control list_controllers"
echo ""
echo "• 查看硬件接口:"
echo "  ros2 control list_hardware_interfaces"
echo ""

echo "=========================================="
echo "诊断完成"
echo "=========================================="
