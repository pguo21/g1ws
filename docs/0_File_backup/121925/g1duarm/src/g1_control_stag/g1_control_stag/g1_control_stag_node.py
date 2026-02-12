#!/usr/bin/env python3
"""
G1 Control Stage Node - Grasp control strategy without MoveIt dependency

功能：
1. 状态管理：WAITING_FOR_INPUT -> WAITING_FOR_MANUAL/YOLO -> EXECUTING
2. 输入验证：验证torso_link坐标系的位姿范围
3. 与g1_controlmoveit集成：
   - 发布/grasp_point (PoseStamped) 给g1_controlmoveit
   - 调用/execute_grasp服务触发MoveIt规划

架构：
- g1_control_stag (本节点): 策略控制、输入验证、模式选择
- g1_controlmoveit (C++): MoveIt规划，发布轨迹给g1_controlros
- g1_controlros (C++): 执行轨迹到真实机器人
"""

import rclpy
from rclpy.node import Node
from rclpy.executors import MultiThreadedExecutor
from rclpy.callback_groups import ReentrantCallbackGroup
import threading

# ROS2 Messages
from std_msgs.msg import String
from std_srvs.srv import Trigger
from geometry_msgs.msg import PoseStamped


class G1ControlStag(Node):
    """G1 Control Stage Node - Strategy only"""
    
    def __init__(self):
        super().__init__('g1_control_stag')
        
        # 参数声明
        self.declare_parameter('robot_base_frame', 'torso_link')
        
        # 获取参数
        self.robot_base_frame = self.get_parameter('robot_base_frame').value
        
        self.get_logger().info("G1 Control Stage Node Initializing...")
        self.get_logger().info(f"Robot base frame: {self.robot_base_frame}")
        self.get_logger().info("Strategy node - works with g1_controlmoveit for MoveIt planning")
        
        # 状态管理
        self.current_state = "WAITING_FOR_INPUT"
        self.has_valid_grasp_pose = False
        self.target_pose = None
        self.input_mode = None  # "manual" or "yolo"
        
        # 线程锁
        self.state_lock = threading.Lock()
        
        # Callback group for multi-threading
        self.callback_group = ReentrantCallbackGroup()
        
        # ROS2 Communications
        self.setup_ros_communications()
        
        # 客户端：调用g1_controlmoveit的服务
        self.execute_grasp_client = self.create_client(
            Trigger,
            '/execute_grasp'
        )
        
        # 客户端：调用move_group的home位置服务
        self.move_to_home_client = self.create_client(
            Trigger,
            '/move_to_home'
        )
        
        # g1_controlros会自动处理预抓取姿态
        self.get_logger().info("g1_controlros will handle pre-grasping automatically")
        self.prompt_user_input_selection()
        
    def setup_ros_communications(self):
        """设置ROS2通信接口"""
        
        # 订阅YOLO抓取目标（直接PoseStamped）
        self.yolo_pose_sub = self.create_subscription(
            PoseStamped,
            '/yolo_grasp_pose',
            self.yolo_pose_callback,
            10,
            callback_group=self.callback_group
        )
        
        # 服务：选择手动输入模式
        self.manual_mode_service = self.create_service(
            Trigger,
            '/select_manual_mode',
            self.select_manual_mode_callback,
            callback_group=self.callback_group
        )
        
        # 服务：选择YOLO模式
        self.yolo_mode_service = self.create_service(
            Trigger,
            '/select_yolo_mode',
            self.select_yolo_mode_callback,
            callback_group=self.callback_group
        )
        
        # 订阅手动输入的目标位姿
        self.manual_pose_sub = self.create_subscription(
            PoseStamped,
            '/manual_grasp_pose',
            self.manual_pose_callback,
            10,
            callback_group=self.callback_group
        )
        
        # 发布器：grasp pose给g1_controlmoveit
        self.grasp_pose_pub = self.create_publisher(
            PoseStamped,
            '/grasp_point',
            10
        )
        
        # 发布器：状态信息
        self.status_pub = self.create_publisher(
            String,
            '/g1_control_stag/status',
            10
        )
        
        # 定时器：状态更新
        self.status_timer = self.create_timer(1.0, self.publish_status)
    
    def prompt_user_input_selection(self):
        """提示用户选择输入模式"""
        self.get_logger().info("=" * 60)
        self.get_logger().info("G1 Control Stage - Input Mode Selection")
        self.get_logger().info("=" * 60)
        self.get_logger().info("")
        self.get_logger().info("Please select input mode:")
        self.get_logger().info("1. Manual Input Mode:")
        self.get_logger().info("     ros2 service call /select_manual_mode std_srvs/srv/Trigger")
        self.get_logger().info("")
        self.get_logger().info("2. YOLO Detection Mode:")
        self.get_logger().info("     ros2 service call /select_yolo_mode std_srvs/srv/Trigger")
        self.get_logger().info("")
        self.get_logger().info("=" * 60)
    
    def select_manual_mode_callback(self, request, response):
        """选择手动输入模式"""
        with self.state_lock:
            if self.current_state != "WAITING_FOR_INPUT":
                response.success = False
                response.message = f"Cannot select mode in state: {self.current_state}"
                return response
            
            self.input_mode = "manual"
            self.current_state = "WAITING_FOR_MANUAL"
        
        self.get_logger().info("Manual input mode selected!")
        self.show_manual_input_guide()
        
        response.success = True
        response.message = "Manual input mode activated"
        return response
    
    def select_yolo_mode_callback(self, request, response):
        """选择YOLO模式"""
        with self.state_lock:
            if self.current_state != "WAITING_FOR_INPUT":
                response.success = False
                response.message = f"Cannot select mode in state: {self.current_state}"
                return response
            
            self.input_mode = "yolo"
            self.current_state = "WAITING_FOR_YOLO"
        
        self.get_logger().info("YOLO detection mode selected!")
        self.get_logger().info("Waiting for YOLO pose on topic: /yolo_grasp_pose")
        
        response.success = True
        response.message = "YOLO detection mode activated"
        return response
    
    def show_manual_input_guide(self):
        """显示手动输入指南"""
        self.get_logger().info("=" * 60)
        self.get_logger().info("Manual Input Guide - torso_link Coordinates")
        self.get_logger().info("=" * 60)
        self.get_logger().info("")
        self.get_logger().info("Coordinate Range (torso_link):")
        self.get_logger().info("  X: [0.0, 1.0]   (forward)")
        self.get_logger().info("  Y: [-0.8, 0.8]  (left/right)")
        self.get_logger().info("  Z: [-1.0, 1.0]  (up/down)")
        self.get_logger().info("")
        self.get_logger().info("Example Command:")
        self.get_logger().info("ros2 topic pub --once /manual_grasp_pose geometry_msgs/msg/PoseStamped \\")
        self.get_logger().info("'{")
        self.get_logger().info("  header: {frame_id: \"torso_link\"},")
        self.get_logger().info("  pose: {")
        self.get_logger().info("    position: {x: 0.35, y: 0.15, z: 0.1},")
        self.get_logger().info("    orientation: {x: 0.0, y: 0.0, z: 0.0, w: 1.0}")
        self.get_logger().info("  }")
        self.get_logger().info("}'")
        self.get_logger().info("")
        self.get_logger().info("Ready for manual input on topic: /manual_grasp_pose")
        self.get_logger().info("=" * 60)
    
    def manual_pose_callback(self, msg: PoseStamped):
        """手动输入位姿回调"""
        with self.state_lock:
            if self.current_state != "WAITING_FOR_MANUAL":
                self.get_logger().warn("Ignoring manual input - not in manual mode")
                return
        
        # 验证输入范围
        if not self.validate_input(msg):
            return
        
        self.get_logger().info(f"Received manual input: pos=[{msg.pose.position.x:.3f}, {msg.pose.position.y:.3f}, {msg.pose.position.z:.3f}]")
        
        # 发布验证后的pose
        self.publish_validated_pose(msg)
        
        # 回到等待输入状态
        with self.state_lock:
            self.current_state = "WAITING_FOR_INPUT"
            self.input_mode = None
        
        self.prompt_user_input_selection()
    
    def validate_input(self, msg: PoseStamped) -> bool:
        """验证输入位姿的范围 - 仅支持torso_link坐标系"""
        pos = msg.pose.position
        
        # 验证坐标系
        if msg.header.frame_id != self.robot_base_frame:
            self.get_logger().error(f"Invalid frame_id: {msg.header.frame_id}. Expected: {self.robot_base_frame}")
            return False
        
        # 验证X范围
        if not (0.0 <= pos.x <= 1.0):
            self.get_logger().error(f"X position {pos.x:.3f} out of range [0.0, 1.0]")
            return False
        
        # 验证Y范围
        if not (-0.8 <= pos.y <= 0.8):
            self.get_logger().error(f"Y position {pos.y:.3f} out of range [-0.8, 0.8]")
            return False
        
        # 验证Z范围
        if not (-1.0 <= pos.z <= 1.0):
            self.get_logger().error(f"Z position {pos.z:.3f} out of range [-1.0, 1.0]")
            return False
        
        self.get_logger().info("Input validation passed")
        return True
    
    def yolo_pose_callback(self, msg: PoseStamped):
        """YOLO抓取位姿回调"""
        with self.state_lock:
            if self.current_state != "WAITING_FOR_YOLO":
                self.get_logger().warn("Ignoring YOLO input - not in YOLO mode")
                return
        
        # 验证输入范围
        if not self.validate_input(msg):
            return
        
        self.get_logger().info(f"Received YOLO pose: pos=[{msg.pose.position.x:.3f}, {msg.pose.position.y:.3f}, {msg.pose.position.z:.3f}]")
        
        # 发布验证后的pose
        self.publish_validated_pose(msg)
        
        # 回到等待输入状态
        with self.state_lock:
            self.current_state = "WAITING_FOR_INPUT"
            self.input_mode = None
        
        self.prompt_user_input_selection()
    
    def publish_validated_pose(self, pose: PoseStamped):
        """发布经过验证的目标位姿并触发g1_controlmoveit执行"""
        # 发布完整pose给g1_controlmoveit
        self.grasp_pose_pub.publish(pose)
        self.get_logger().info("Published grasp pose to /grasp_point")
        
        with self.state_lock:
            self.current_state = "EXECUTING"
            self.target_pose = pose
            self.has_valid_grasp_pose = True
        
        # 等待g1_controlmoveit服务可用
        self.get_logger().info("Waiting for g1_controlmoveit service...")
        if not self.execute_grasp_client.wait_for_service(timeout_sec=5.0):
            self.get_logger().error("g1_controlmoveit service not available!")
            self.get_logger().error("   Make sure g1_controlmoveit is running")
            return
        
        # 调用执行抓取服务
        self.get_logger().info("Calling /execute_grasp service...")
        request = Trigger.Request()
        future = self.execute_grasp_client.call_async(request)
        future.add_done_callback(self.grasp_execution_callback)
    
    def grasp_execution_callback(self, future):
        """抓取执行回调"""
        try:
            response = future.result()
            if response.success:
                self.get_logger().info("Grasp execution completed successfully")
                self.get_logger().info(f"Message: {response.message}")
            else:
                self.get_logger().error("Grasp execution failed")
                self.get_logger().error(f"Message: {response.message}")
        except Exception as e:
            self.get_logger().error(f"Service call failed: {str(e)}")
    
    def publish_status(self):
        """发布状态信息"""
        status_msg = String()
        with self.state_lock:
            status_msg.data = f"State: {self.current_state}, Mode: {self.input_mode}, Valid grasp: {self.has_valid_grasp_pose}"
        self.status_pub.publish(status_msg)


def main(args=None):
    """Main entry point"""
    rclpy.init(args=args)
    
    # 创建节点
    node = G1ControlStag()
    
    # 使用多线程执行器
    executor = MultiThreadedExecutor()
    executor.add_node(node)
    
    try:
        node.get_logger().info("G1 Control Stage Node started!")
        executor.spin()
    except KeyboardInterrupt:
        node.get_logger().info("G1 Control Stage Node shutting down...")
    finally:
        node.destroy_node()
        rclpy.shutdown()


if __name__ == '__main__':
    main()
