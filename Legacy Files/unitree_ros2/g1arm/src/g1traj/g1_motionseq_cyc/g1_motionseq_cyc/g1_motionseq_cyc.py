import rclpy
from rclpy.node import Node
from rclpy.duration import Duration
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from sensor_msgs.msg import JointState
import yaml
import numpy as np
import time

# 将G1的关节名列表定义为全局常量，方便在多个地方使用
G1_JOINT_NAMES = [
    # 腿部和腰部 (0-14)
    "L_Hip_Pitch", "L_Hip_Roll", "L_Hip_Yaw", "L_Knee_Joint", "L_Ankle_Pitch", "L_Ankle_Roll",
    "R_Hip_Pitch", "R_Hip_Roll", "R_Hip_Yaw", "R_Knee_Joint", "R_Ankle_Pitch", "R_Ankle_Roll",
    "Waist_Pitch", "Waist_Roll", "Waist_Yaw",
    # 左臂 (15-21)
    "L_Shoulder_Pitch", "L_Shoulder_Roll", "L_Shoulder_Yaw", "L_Elbow_Joint",
    "L_Wrist_Roll", "L_Wrist_Pitch", "L_Wrist_Yaw",
    # 右臂 (22-28)
    "R_Shoulder_Pitch", "R_Shoulder_Roll", "R_Shoulder_Yaw", "R_Elbow_Joint",
    "R_Wrist_Roll", "R_Wrist_Pitch", "R_Wrist_Yaw"
]

# 我们只控制手臂关节
ARM_JOINT_NAMES = G1_JOINT_NAMES[15:]

class G1ControllerNode(Node):
    """一个功能完整的状态机控制器，复刻原始C++的控制逻辑"""

    def __init__(self):
        super().__init__('g1_controller_node')

        # 从ROS参数获取配置
        self.declare_parameter('seq_filepath', '/path/to/your/default.seq')
        self.declare_parameter('init_duration_sec', 3.0)
        self.declare_parameter('trajectory_duration_sec', 10.0)
        
        self.seq_filepath = self.get_parameter('seq_filepath').get_parameter_value().string_value
        self.init_duration = self.get_parameter('init_duration_sec').get_parameter_value().double_value
        self.trajectory_duration = self.get_parameter('trajectory_duration_sec').get_parameter_value().double_value

        # 创建发布者和订阅者
        self.traj_publisher_ = self.create_publisher(JointTrajectory, '/g1_joint_trajectory_controller/joint_trajectory', 10)
        self.state_subscriber_ = self.create_subscription(JointState, '/joint_states', self.state_callback, 10)

        # 状态管理变量
        self.current_positions = None
        self.initial_positions = None
        self.robot_state = "INITIALIZING"  # 初始状态为“正在归零”
        self.start_time = self.get_clock().now()
        
        # 主控制循环，每秒触发50次 (20ms)
        self.control_timer = self.create_timer(0.02, self.control_loop_callback)
        
        self.get_logger().info(f"G1 Controller Node started. File: '{self.seq_filepath}'")
        self.get_logger().info(f"State: {self.robot_state}, Init Duration: {self.init_duration}s")


    def state_callback(self, msg: JointState):
        """回调函数：更新机器人的当前状态"""
        self.current_positions = np.array(msg.position)
        if self.robot_state == "INITIALIZING" and self.initial_positions is None:
            self.initial_positions = self.current_positions
            self.get_logger().info("Initial joint positions locked for zeroing sequence.")

    def control_loop_callback(self):
        """主控制循环：实现状态机逻辑"""
        if self.current_positions is None or self.initial_positions is None:
            self.get_logger().warn("Waiting for first joint state message...", throttle_duration_sec=5)
            return

        # 状态一：初始化/归零 (模仿C++ Stage 1)
        if self.robot_state == "INITIALIZING":
            elapsed_time = (self.get_clock().now() - self.start_time).nanoseconds / 1e9

            if elapsed_time < self.init_duration:
                ratio = min(elapsed_time / self.init_duration, 1.0)
                # 线性插值计算归零过程中的目标位置 (只让手臂关节归零)
                q_target = self.initial_positions.copy()
                q_target[15:] = (1.0 - ratio) * self.initial_positions[15:]
                # 发布这个单点的、插值计算出的轨迹指令
                self.publish_single_point(q_target, G1_JOINT_NAMES)
            else:
                # 归零结束，切换到轨迹播放状态
                self.get_logger().info(f"Initialization complete. Switching to TRACKING state.")
                self.robot_state = "TRACKING"
                # 加载并发布完整的.seq轨迹
                full_trajectory = self.create_trajectory_from_seq(self.seq_filepath, self.trajectory_duration)
                if full_trajectory:
                    self.traj_publisher_.publish(full_trajectory)
                    self.get_logger().info(f"Published full trajectory. It will run for {self.trajectory_duration} seconds.")
                else:
                    self.get_logger().error("Failed to create trajectory from .seq file, will reset.")
                    time.sleep(1) # 等待一下，避免错误刷屏
                # 无论成功失败，都重置计时器，准备下一个循环
                self.start_time = self.get_clock().now()

        # 状态二：等待轨迹播放结束 (模仿C++ Stage 2)
        elif self.robot_state == "TRACKING":
            elapsed_time = (self.get_clock().now() - self.start_time).nanoseconds / 1e9
            if elapsed_time > self.trajectory_duration:
                # 轨迹播放时间到，切换回归零状态，实现循环
                self.get_logger().info("Trajectory finished. Resetting to INITIALIZING state for the next loop.")
                self.robot_state = "INITIALIZING"
                self.start_time = self.get_clock().now()
                self.initial_positions = self.current_positions # 更新下一次归零的初始位置

    def publish_single_point(self, positions, joint_names):
        """辅助函数：发布只包含一个时间点的轨迹"""
        traj_msg = JointTrajectory()
        traj_msg.header.stamp = self.get_clock().now().to_msg()
        traj_msg.joint_names = joint_names
        
        point = JointTrajectoryPoint()
        point.positions = [float(p) for p in positions]
        # 告诉驱动在控制周期内(20ms)到达这个微小的目标
        point.time_from_start = rclpy.duration.Duration(nanoseconds=20000000).to_msg()
        
        traj_msg.points.append(point)
        self.traj_publisher_.publish(traj_msg)

    def create_trajectory_from_seq(self, filepath: str, total_duration_sec: float):
        """从.seq文件加载数据，并创建完整的JointTrajectory消息"""
        try:
            with open(filepath, 'r') as file:
                motion_data = yaml.safe_load(file)
            frames = motion_data['components'][1]['frames']
            if not frames:
                self.get_logger().error(f"No frames found in '{filepath}'")
                return None
        except Exception as e:
            self.get_logger().error(f"Failed to load or parse YAML file '{filepath}': {e}")
            return None

        traj_msg = JointTrajectory()
        traj_msg.header.stamp = self.get_clock().now().to_msg()
        # .seq文件只包含手臂关节数据
        traj_msg.joint_names = ARM_JOINT_NAMES

        num_frames = len(frames)
        time_increment = total_duration_sec / num_frames if num_frames > 0 else 0
        current_time_sec = 0.0

        for frame_positions in frames:
            point = JointTrajectoryPoint()
            point.positions = [float(p) for p in frame_positions]
            current_time_sec += time_increment
            sec = int(current_time_sec)
            nanosec = int((current_time_sec - sec) * 1e9)
            point.time_from_start = rclpy.duration.Duration(seconds=sec, nanoseconds=nanosec).to_msg()
            traj_msg.points.append(point)
        
        return traj_msg


def main(args=None):
    rclpy.init(args=args)
    g1_controller_node = G1ControllerNode()
    
    # 让节点持续运行，处理所有回调（状态接收、定时器循环）
    rclpy.spin(g1_controller_node)
    
    g1_controller_node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()