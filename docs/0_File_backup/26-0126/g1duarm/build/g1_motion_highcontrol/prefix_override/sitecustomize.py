import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/home/ntu/g1ws/unitree_ros2/g1duarm/install/g1_motion_highcontrol'
