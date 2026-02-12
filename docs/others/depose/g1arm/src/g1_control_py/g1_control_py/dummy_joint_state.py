import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
import time

class DummyJointStatePublisher(Node):
    def __init__(self):
        super().__init__('dummy_joint_state_publisher')
        self.publisher_ = self.create_publisher(JointState, 'joint_states', 10)
        self.timer = self.create_timer(0.1, self.publish_joint_states)  # 10 Hz
        
        # 手部关节（原有）
        self.hand_joints = [
            'L_index_proximal_joint', 'L_middle_proximal_joint', 'L_pinky_proximal_joint',
            'L_ring_proximal_joint', 'L_thumb_proximal_yaw_joint', 'L_thumb_proximal_pitch_joint',
            'R_index_proximal_joint', 'R_middle_proximal_joint', 'R_pinky_proximal_joint',
            'R_ring_proximal_joint', 'R_thumb_proximal_yaw_joint', 'R_thumb_proximal_pitch_joint'
        ]
        
        # 腿部关节 - 设置为站立姿态（避免碰撞）
        self.leg_joints = {
            'left_hip_pitch_joint': -0.3,    # 髋部前倾
            'left_hip_roll_joint': 0.0,
            'left_hip_yaw_joint': 0.0,
            'left_knee_joint': 0.6,          # 膝盖弯曲
            'left_ankle_pitch_joint': -0.3,  # 踝部补偿
            'left_ankle_roll_joint': 0.0,
            
            'right_hip_pitch_joint': -0.3,
            'right_hip_roll_joint': 0.0,
            'right_hip_yaw_joint': 0.0,
            'right_knee_joint': 0.6,
            'right_ankle_pitch_joint': -0.3,
            'right_ankle_roll_joint': 0.0,
        }
        
        # 腰部关节 - 保持直立
        self.waist_joints = {
            'waist_yaw_joint': 0.0,
            'waist_roll_joint': 0.0,
            'waist_pitch_joint': 0.0,
        }
        
        self.get_logger().info("发布腿部、腰部、手部假关节状态（避免碰撞检测失败）")

    def publish_joint_states(self):
        msg = JointState()
        msg.header.stamp = self.get_clock().now().to_msg()
        
        # 手部关节（保持0）
        for joint in self.hand_joints:
            msg.name.append(joint)
            msg.position.append(0.0)
            msg.velocity.append(0.0)
            msg.effort.append(0.0)
        
        # 腿部关节（站立姿态）
        for joint, position in self.leg_joints.items():
            msg.name.append(joint)
            msg.position.append(position)
            msg.velocity.append(0.0)
            msg.effort.append(0.0)
        
        # 腰部关节（直立）
        for joint, position in self.waist_joints.items():
            msg.name.append(joint)
            msg.position.append(position)
            msg.velocity.append(0.0)
            msg.effort.append(0.0)
        
        self.publisher_.publish(msg)


def main(args=None):
    rclpy.init(args=args)
    node = DummyJointStatePublisher()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
