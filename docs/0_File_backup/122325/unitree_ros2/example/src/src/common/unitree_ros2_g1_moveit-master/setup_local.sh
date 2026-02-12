#!/bin/bash
echo "Setup unitree ros2 simulation environment"

source /opt/ros/humble/setup.bash
source $HOME/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash
source $HOME/g1ws/unitree_ros2/g1duarm/install/setup.bash
source $HOME/g1ws/ws_moveit/install/setup.bash

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI='<CycloneDDS><Domain><General><Interfaces>
                            <NetworkInterface name="lo" priority="default" multicast="default" />
                        </Interfaces></General></Domain></CycloneDDS>'

# G1 Robot Configuration for MoveIt2 Bridge
export UNITREE_SDK_CONFIG_DIR=$HOME/g1ws/unitree_ros2/example/src/resource/
export G1_RESOURCE_DIR=$HOME/g1ws/unitree_ros2/example/src/resource/

echo "G1 MoveIt2 Bridge environment configured"
echo "UNITREE_SDK_CONFIG_DIR: $UNITREE_SDK_CONFIG_DIR"


