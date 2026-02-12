#!/bin/bash
# 测试Unitree SDK LocoClient
cd /home/ntu/g1ws/unitree_sdk2_python/example/g1/high_level

echo "========================================"
echo "Testing Unitree SDK LocoClient"
echo "========================================"
echo ""
echo "Available commands:"
echo "  list - 显示所有可用命令"
echo "  0 - damp (阻尼模式)"
echo "  1 - Squat2StandUp (从蹲下站起)"
echo "  2 - StandUp2Squat (站立到蹲下)"
echo "  3 - move forward"
echo "  4 - move lateral"
echo "  5 - move rotate"
echo ""
echo "Starting g1_loco_client_example.py..."
echo "========================================"
echo ""

python3 g1_loco_client_example.py eno1
