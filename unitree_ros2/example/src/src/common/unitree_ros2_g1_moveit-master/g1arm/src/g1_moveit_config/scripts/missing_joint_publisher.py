#!/usr/bin/env python3

import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from std_msgs.msg import Header

class MissingJointPublisher(Node):
    def __init__(self):
        super().__init__('missing_joint_publisher')
        
        # Publisher for joint states
        self.joint_pub = self.create_publisher(JointState, '/joint_states', 10)
        
        # Timer to publish missing joint states
        self.timer = self.create_timer(0.1, self.publish_missing_joints)  # 10 Hz
        
        # Define missing joints (legs, hands, floating base)
        self.missing_joints = [
            'floating_base_joint',
            'left_hip_pitch_joint',
            'left_hip_roll_joint', 
            'left_hip_yaw_joint',
            'left_knee_joint',
            'left_ankle_pitch_joint',
            'left_ankle_roll_joint',
            'right_hip_pitch_joint',
            'right_hip_roll_joint',
            'right_hip_yaw_joint', 
            'right_knee_joint',
            'right_ankle_pitch_joint',
            'right_ankle_roll_joint',
            'L_index_proximal_joint',
            'L_middle_proximal_joint',
            'L_pinky_proximal_joint',
            'L_ring_proximal_joint',
            'L_thumb_proximal_yaw_joint',
            'L_thumb_proximal_pitch_joint',
            'R_index_proximal_joint',
            'R_middle_proximal_joint', 
            'R_pinky_proximal_joint',
            'R_ring_proximal_joint',
            'R_thumb_proximal_yaw_joint',
            'R_thumb_proximal_pitch_joint'
        ]
        
        self.get_logger().info(f'Publishing states for {len(self.missing_joints)} missing joints')

    def publish_missing_joints(self):
        msg = JointState()
        msg.header = Header()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.header.frame_id = ''
        
        msg.name = self.missing_joints
        msg.position = [0.0] * len(self.missing_joints)  # All zeros
        msg.velocity = [0.0] * len(self.missing_joints)   # All zeros
        msg.effort = []  # Empty effort array
        
        self.joint_pub.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = MissingJointPublisher()
    
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()

if __name__ == '__main__':
    main()