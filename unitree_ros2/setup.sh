#!/bin/bash
echo "Setup unitree ros2 environment"

# Activate the conda environment where pinocchio and other dependencies are installed
# source ~/miniconda3/etc/profile.d/conda.sh
# conda activate tv                   
# source $HOME/g1ws/unitree_ros2/g1control_py/install/setup.bash
# source $HOME/g1ws/unitree_ros2/g1arm/install/setup.bash
# source $HOME/g1ws/ws_moveit/install/setup.bash  # Commented out - path doesn't exist

source /opt/ros/humble/setup.bash
source $HOME/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash
source $HOME/g1ws/unitree_ros2/example/install/setup.bash
source $HOME/g1ws/unitree_ros2/g1duarm/install/setup.bash
source $HOME/g1ws/unitree_ros2/ocs2_ros2/install/setup.bash
source $HOME/g1ws/unitree_ros2/trac_ik/install/setup.bash

# Ensure locally-built CycloneDDS 0.10.5 is loaded instead of system 0.8.2
# The system libddsc.so.0 (0.8.2) does not support <Interfaces> in XML config
export LD_LIBRARY_PATH=$HOME/g1ws/unitree_ros2/cyclonedds_ws/install/cyclonedds/lib:$LD_LIBRARY_PATH

# Set ROS Domain ID to 0 (default, matches G1 robot)
export ROS_DOMAIN_ID=0
export ROS_LOCALHOST_ONLY=0

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI='<CycloneDDS><Domain><General><Interfaces>
                            <NetworkInterface name="eno1" priority="default" multicast="default" />
                        </Interfaces></General></Domain></CycloneDDS>'                   

# G1 Robot Configuration for MoveIt2 Bridge
export UNITREE_SDK_CONFIG_DIR=$HOME/g1ws/unitree_ros2/example/src/resource/
export G1_RESOURCE_DIR=$HOME/g1ws/unitree_ros2/example/src/resource/

echo "G1 MoveIt2 Bridge environment configured"
echo "UNITREE_SDK_CONFIG_DIR: $UNITREE_SDK_CONFIG_DIR"
