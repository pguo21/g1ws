# G1 Control Stage & Bridge

## Overview
This package contains two main nodes for the G1 Dual Arm system:
1.  **`g1_control_stag_node`**: Handles high-level grasping logic, state machine, and user interaction (YOLO/Manual modes).
2.  **`g1_bridge_node`**: Acts as a bridge between ROS 2 and Unitree DDS. It also handles body stabilization using the high-level `LocoClient`.

## TF Configuration (World -> Pelvis)

### Current Setup (Static TF)
Currently, the transform from `world` to `pelvis` is handled by a `static_transform_publisher` in `g1_moveit_planning.launch.py`.
It assumes the robot is standing at a fixed height (e.g., 0.82m) with no rotation. This is sufficient for relative manipulation tasks where the target is defined relative to the robot's body.

### Future Improvement (Dynamic TF via IMU)
To reflect the actual body orientation (pitch/roll) in RViz (e.g., if the robot sways or tilts), we can move the TF publishing logic into `g1_bridge_node` and use the real-time IMU data from `rt/lowstate`.

**Implementation Guide:**

1.  **Remove** the `static_tf_node` from `g1_moveit_planning.launch.py`.
2.  **Update** `g1_bridge_node.py` to broadcast the TF using the IMU quaternion.

**Code Snippet for `g1_bridge_node.py`:**

```python
from tf2_ros import TransformBroadcaster
from geometry_msgs.msg import TransformStamped

class Ros2ToDDS(Node):
    def __init__(self):
        # ... existing init ...
        
        # Initialize TF Broadcaster
        self.tf_broadcaster = TransformBroadcaster(self)

    def dds_state_callback(self):
        # ... existing code (reading dds_data, publishing ros_msg) ...
        
        # --- Dynamic TF: Publish world -> pelvis ---
        t = TransformStamped()
        t.header.stamp = self.get_clock().now().to_msg()
        t.header.frame_id = 'world'
        t.child_frame_id = 'pelvis' # Ensure this matches your URDF root link

        # Position: Fixed height (approximate, since we don't have odometry)
        t.transform.translation.x = 0.0
        t.transform.translation.y = 0.0
        t.transform.translation.z = 0.82 

        # Orientation: Use real-time IMU data
        # Note: Check quaternion order (w,x,y,z vs x,y,z,w) for your specific library version
        # DDS usually provides [w, x, y, z] or [x, y, z, w]. 
        # Below assumes dds_data.imu_state.quaternion is [w, x, y, z] and ROS needs x,y,z,w
        t.transform.rotation.x = dds_data.imu_state.quaternion[1]
        t.transform.rotation.y = dds_data.imu_state.quaternion[2]
        t.transform.rotation.z = dds_data.imu_state.quaternion[3]
        t.transform.rotation.w = dds_data.imu_state.quaternion[0]

        self.tf_broadcaster.sendTransform(t)
```
