#!/bin/bash
echo "Setup unitree ros2 environment"

# Activate the conda environment where pinocchio and other dependencies are installed
# source ~/miniconda3/etc/profile.d/conda.sh
# conda activate tv

source /opt/ros/humble/setup.bash
source $HOME/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash
source $HOME/g1ws/unitree_ros2/example/install/setup.bash
source $HOME/g1ws/unitree_ros2/g1arm/install/setup.bash
source $HOME/g1ws/ws_moveit/install/setup.bash

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export CYCLONEDDS_URI='<CycloneDDS><Domain><General><Interfaces>
                            <NetworkInterface name="eno1" priority="default" multicast="default" />
                        </Interfaces></General></Domain></CycloneDDS>'
