#!/bin/bash
echo "Setup unitree ros2 simulation environment"

source /opt/ros/humble/setup.bash
source $HOME/g1ws/unitree_ros2/cyclonedds_ws/install/setup.bash
source $HOME/g1ws/unitree_ros2/example/install/setup.bash
# source $HOME/g1ws/unitree_ros2/g1control_py/install/setup.bash
source $HOME/g1ws/unitree_ros2/g1arm/install/setup.bash
source $HOME/g1ws/ws_moveit/install/setup.bash

export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp

export CYCLONEDDS_URI='<CycloneDDS><Domain><General><Interfaces>
                            <NetworkInterface name="lo" priority="default" multicast="default" />
                        </Interfaces></General></Domain></CycloneDDS>'


