#!/usr/bin/env python3
"""
G1 Control Stage Node - 抓取控制策略节点

功能：
- 状态管理和输入验证
- MoveIt规划触发
- 自动夹爪控制（到达目标3秒后闭合）
"""

import rclpy
from rclpy.node import Node
from rclpy.executors import MultiThreadedExecutor
from rclpy.callback_groups import ReentrantCallbackGroup
import threading

from std_msgs.msg import String
from std_srvs.srv import Trigger, SetBool
from geometry_msgs.msg import PoseStamped


class G1ControlStag(Node):
    
    def __init__(self):
        super().__init__('g1_control_stag')
        
        # 参数
        self.declare_parameter('robot_base_frame', 'torso_link')
        self.declare_parameter('gripper_close_delay', 3.0)
        
        self.robot_base_frame = self.get_parameter('robot_base_frame').value
        self.gripper_close_delay = self.get_parameter('gripper_close_delay').value
        
        # 状态
        self.current_state = "WAITING_FOR_INPUT"
        self.has_valid_grasp_pose = False
        self.target_pose = None
        self.input_mode = None
        self.gripper_timer = None
        self.state_lock = threading.Lock()
        
        # 回调组
        self.callback_group = ReentrantCallbackGroup()
        
        # 通信接口
        self.setup_ros_communications()
        
        # 客户端
        self.execute_grasp_client = self.create_client(Trigger, '/execute_grasp')
        self.gripper_client = self.create_client(SetBool, '/set_gripper', callback_group=self.callback_group)
        
        self.get_logger().info("G1 Control Stage initialized")
        self.prompt_user_input_selection()
        
    def setup_ros_communications(self):
        # 订阅
        self.yolo_pose_sub = self.create_subscription(
            PoseStamped, '/yolo_grasp_pose', self.yolo_pose_callback, 10, callback_group=self.callback_group)
        self.manual_pose_sub = self.create_subscription(
            PoseStamped, '/manual_grasp_pose', self.manual_pose_callback, 10, callback_group=self.callback_group)
        
        # 服务
        self.manual_mode_service = self.create_service(
            Trigger, '/select_manual_mode', self.select_manual_mode_callback, callback_group=self.callback_group)
        self.yolo_mode_service = self.create_service(
            Trigger, '/select_yolo_mode', self.select_yolo_mode_callback, callback_group=self.callback_group)
        
        # 发布
        self.grasp_pose_pub = self.create_publisher(PoseStamped, '/grasp_point', 10)
        self.status_pub = self.create_publisher(String, '/g1_control_stag/status', 10)
        
        # 定时器
        self.status_timer = self.create_timer(1.0, self.publish_status)
    
    def prompt_user_input_selection(self):
        self.get_logger().info("=" * 60)
        self.get_logger().info("Select input mode:")
        self.get_logger().info("  Manual: ros2 service call /select_manual_mode std_srvs/srv/Trigger")
        self.get_logger().info("  YOLO:   ros2 service call /select_yolo_mode std_srvs/srv/Trigger")
        self.get_logger().info("  Reset:  ros2 service call /reset_to_pre_grasp_mode std_srvs/srv/Trigger")
        self.get_logger().info("=" * 60)
    
    def select_manual_mode_callback(self, request, response):
        with self.state_lock:
            if self.current_state != "WAITING_FOR_INPUT":
                response.success = False
                response.message = f"Cannot select mode in state: {self.current_state}"
                return response
            self.input_mode = "manual"
            self.current_state = "WAITING_FOR_MANUAL"
        
        self.get_logger().info("Manual mode activated")
        self.show_manual_input_guide()
        response.success = True
        response.message = "Manual input mode activated"
        return response
    
    def select_yolo_mode_callback(self, request, response):
        with self.state_lock:
            if self.current_state != "WAITING_FOR_INPUT":
                response.success = False
                response.message = f"Cannot select mode in state: {self.current_state}"
                return response
            self.input_mode = "yolo"
            self.current_state = "WAITING_FOR_YOLO"
        
        self.get_logger().info("YOLO mode activated - waiting for /yolo_grasp_pose")
        response.success = True
        response.message = "YOLO detection mode activated"
        return response
    
    def show_manual_input_guide(self):
        self.get_logger().info("Manual input guide (torso_link coordinates):")
        self.get_logger().info("  Range: X[0.0,1.0], Y[-0.8,0.8], Z[-1.0,1.0]")
        self.get_logger().info("  Example: ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped")
        self.get_logger().info("    '{header: {frame_id: \"torso_link\"}, pose: {position: {x: 0.35, y: 0.15, z: 0.1}}}'")
    
    def manual_pose_callback(self, msg: PoseStamped):
        with self.state_lock:
            if self.current_state != "WAITING_FOR_MANUAL":
                return
        
        if not self.validate_input(msg):
            return
        
        self.get_logger().info(f"Manual input received: [{msg.pose.position.x:.3f}, {msg.pose.position.y:.3f}, {msg.pose.position.z:.3f}]")
        self.publish_validated_pose(msg)
        
        with self.state_lock:
            self.current_state = "WAITING_FOR_INPUT"
            self.input_mode = None
        self.prompt_user_input_selection()
    
    def validate_input(self, msg: PoseStamped) -> bool:
        pos = msg.pose.position
        
        if msg.header.frame_id != self.robot_base_frame:
            self.get_logger().error(f"Invalid frame: {msg.header.frame_id}, expected: {self.robot_base_frame}")
            return False
        
        if not (0.0 <= pos.x <= 1.0 and -0.8 <= pos.y <= 0.8 and -1.0 <= pos.z <= 1.0):
            self.get_logger().error(f"Position out of range: [{pos.x:.3f}, {pos.y:.3f}, {pos.z:.3f}]")
            return False
        
        return True
    
    def yolo_pose_callback(self, msg: PoseStamped):
        with self.state_lock:
            if self.current_state != "WAITING_FOR_YOLO":
                return
        
        if not self.validate_input(msg):
            return
        
        self.get_logger().info(f"YOLO input received: [{msg.pose.position.x:.3f}, {msg.pose.position.y:.3f}, {msg.pose.position.z:.3f}]")
        self.publish_validated_pose(msg)
        
        with self.state_lock:
            self.current_state = "WAITING_FOR_INPUT"
            self.input_mode = None
        self.prompt_user_input_selection()
    
    def publish_validated_pose(self, pose: PoseStamped):
        self.grasp_pose_pub.publish(pose)
        self.get_logger().info("Published grasp pose to /grasp_point")
        
        with self.state_lock:
            self.current_state = "EXECUTING"
            self.target_pose = pose
            self.has_valid_grasp_pose = True
        
        if not self.execute_grasp_client.wait_for_service(timeout_sec=5.0):
            self.get_logger().error("Execute grasp service not available!")
            return
        
        self.get_logger().info("Executing grasp...")
        request = Trigger.Request()
        future = self.execute_grasp_client.call_async(request)
        future.add_done_callback(self.grasp_execution_callback)
    
    def grasp_execution_callback(self, future):
        try:
            response = future.result()
            if response.success:
                self.get_logger().info(f"Grasp completed: {response.message}")
                
                # 自动闭合夹爪
                if self.gripper_timer is not None:
                    self.gripper_timer.cancel()
                self.gripper_timer = self.create_timer(
                    self.gripper_close_delay,
                    self.close_gripper_callback,
                    callback_group=self.callback_group
                )
            else:
                self.get_logger().error(f"Grasp failed: {response.message}")
        except Exception as e:
            self.get_logger().error(f"Grasp service error: {str(e)}")
    
    def close_gripper_callback(self):
        if self.gripper_timer is not None:
            self.gripper_timer.cancel()
            self.gripper_timer = None
        
        if not self.gripper_client.wait_for_service(timeout_sec=2.0):
            self.get_logger().warn("Gripper service unavailable - skipping close")
            return
        
        request = SetBool.Request()
        request.data = False  # False = close
        future = self.gripper_client.call_async(request)
        future.add_done_callback(self.gripper_response_callback)
    
    def gripper_response_callback(self, future):
        try:
            response = future.result()
            if response.success:
                self.get_logger().info("Gripper closed - Grasp completed!")
                self.get_logger().info("Reset: ros2 service call /reset_to_pre_grasp_mode std_srvs/srv/Trigger")
                
                with self.state_lock:
                    self.current_state = "WAITING_FOR_INPUT"
                    self.input_mode = None
                self.prompt_user_input_selection()
            else:
                self.get_logger().error(f"Gripper control failed: {response.message}")
        except Exception as e:
            self.get_logger().error(f"Gripper service error: {str(e)}")
    
    def publish_status(self):
        status_msg = String()
        with self.state_lock:
            status_msg.data = f"State: {self.current_state}, Mode: {self.input_mode}"
        self.status_pub.publish(status_msg)


def main(args=None):
    rclpy.init(args=args)
    
    # 创建节点
    node = G1ControlStag()
    
    # 使用多线程执行器
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    
    try:
        executor.spin()
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
