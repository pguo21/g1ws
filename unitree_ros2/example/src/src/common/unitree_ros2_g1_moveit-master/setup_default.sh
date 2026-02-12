#!/bin/bash
echo "Setup unitree ros2 environment with default interface"

source /opt/ros/humble/setup.bash
source $HOME/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash
source $HOME/g1ws/unitree_ros2/example/install/setup.bash
source $HOME/g1ws/unitree_ros2/g1arm/install/setup.bash
source $HOME/g1ws/ws_moveit/install/setup.bash

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
