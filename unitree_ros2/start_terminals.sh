#!/bin/bash
# ============================================
# 一键启动多个终端窗口
# 用法: ./start_terminals.sh
# ============================================

SETUP_SCRIPT="source /home/ntu/g1ws/unitree_ros2/setup.sh"
WORK_DIR="/home/ntu/g1ws/unitree_ros2/g1duarm"

# 终端1: g1_startup launch
gnome-terminal --tab --title="Launch" -- bash -c "
  cd $WORK_DIR && $SETUP_SCRIPT
  echo '=== Terminal 1: Ready for g1_startup ==='
  echo '运行: ros2 launch g1_startup g1_startup.launch.py use_interface:=false use_task:=false use_controlros:=false use_excecutor:=true'
  exec bash
" &

# 终端2: 通用工作终端
gnome-terminal --tab --title="Work" -- bash -c "
  cd $WORK_DIR && $SETUP_SCRIPT
  echo '=== Terminal 2: Work Terminal ==='
  exec bash
" &

# 终端3: 编译终端
gnome-terminal --tab --title="Build" -- bash -c "
  cd $WORK_DIR && $SETUP_SCRIPT
  echo '=== Terminal 3: Build Terminal ==='
  exec bash
" &

# 终端4: 监控/调试终端
gnome-terminal --tab --title="Monitor" -- bash -c "
  cd $WORK_DIR && $SETUP_SCRIPT
  echo '=== Terminal 4: Monitor Terminal ==='
  exec bash
" &

echo "已启动 4 个终端标签页"
