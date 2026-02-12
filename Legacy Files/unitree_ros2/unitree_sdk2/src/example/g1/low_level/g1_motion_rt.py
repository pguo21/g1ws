import rclpy
from rclpy.node import Node
from rclpy.action import ActionServer
from rclpy.duration import Duration as rclpyDuration
import time
import yaml
import numpy as np

# 从我们刚刚定义的action文件中导入类型
from your_package_name.action import ExecuteTrajectory 
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint

# 假设G1JointNames可以从一个共享文件中获取，或者在这里定义
ARM_JOINT_NAMES = [
    "L_Shoulder_Pitch", "L_Shoulder_Roll", "L_Shoulder_Yaw", "L_Elbow_Joint",
    "L_Wrist_Roll", "L_Wrist_Pitch", "L_Wrist_Yaw",
    "R_Shoulder_Pitch", "R_Shoulder_Roll", "R_Shoulder_Yaw", "R_Elbow_Joint",
    "R_Wrist_Roll", "R_Wrist_Pitch", "R_Wrist_Yaw"
]

class G1ActionServer(Node):
    def __init__(self):
        super().__init__('g1_action_server')
        
        # 创建一个轨迹发布者，用于给C++驱动发送指令
        self.traj_publisher_ = self.create_publisher(
            JointTrajectory, '/g1_joint_trajectory_controller/joint_trajectory', 10)

        # 创建Action Server
        # 它会一直监听，等待新的任务目标
        self._action_server = ActionServer(
            self,
            ExecuteTrajectory,
            'execute_g1_trajectory', # 这是Action的名称，客户端通过这个名字来调用
            self.execute_callback) # 当收到新目标时，要执行的回调函数

        self.get_logger().info('G1 Trajectory Action Server is ready and waiting for goals.')

    def execute_callback(self, goal_handle):
        """
        这个函数在每次接收到新的Action Goal时被调用。
        它负责完成“接收一次，跑一次”的全部逻辑。
        """
        request = goal_handle.request
        self.get_logger().info(
            f"Received new goal: Execute '{request.seq_filepath}' "
            f"in {request.trajectory_duration} seconds.")

        # 1. 加载和解析.seq文件
        try:
            with open(request.seq_filepath, 'r') as file:
                frames = yaml.safe_load(file)['components'][1]['frames']
            if not frames:
                raise ValueError("No frames found in trajectory file.")
        except Exception as e:
            self.get_logger().error(f"Failed to load/parse file: {e}")
            goal_handle.abort() # 任务失败，终止
            result = ExecuteTrajectory.Result()
            result.success = False
            result.message = f"Failed to load file: {e}"
            return result

        # 2. 创建完整的JointTrajectory消息
        traj_msg = JointTrajectory()
        traj_msg.header.stamp = self.get_clock().now().to_msg()
        traj_msg.joint_names = ARM_JOINT_NAMES
        
        num_frames = len(frames)
        time_increment = request.trajectory_duration / num_frames if num_frames > 0 else 0
        current_time_sec = 0.0

        for frame_positions in frames:
            point = JointTrajectoryPoint()
            point.positions = [float(p) for p in frame_positions]
            current_time_sec += time_increment
            sec = int(current_time_sec)
            nanosec = int((current_time_sec - sec) * 1e9)
            point.time_from_start = rclpyDuration(seconds=sec, nanoseconds=nanosec).to_msg()
            traj_msg.points.append(point)

        # 3. 发布完整的轨迹给C++驱动节点去执行
        self.traj_publisher_.publish(traj_msg)
        self.get_logger().info('Trajectory published to C++ driver. Monitoring execution...')
        
        # 4. 监控执行过程，并发送反馈
        feedback_msg = ExecuteTrajectory.Feedback()
        feedback_msg.total_frames = num_frames
        
        start_time = self.get_clock().now()
        while rclpy.ok():
            # 检查是否有来自客户端的“取消任务”请求
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                self.get_logger().info('Goal canceled!')
                result = ExecuteTrajectory.Result()
                result.success = False
                result.message = "Trajectory execution canceled by client."
                return result

            # 计算执行进度
            elapsed_time = (self.get_clock().now() - start_time).nanoseconds / 1e9
            
            # 发送反馈
            progress = min(elapsed_time / request.trajectory_duration, 1.0)
            feedback_msg.current_frame = int(progress * num_frames)
            goal_handle.publish_feedback(feedback_msg)
            
            # 如果执行时间到，则认为任务成功
            if elapsed_time >= request.trajectory_duration:
                break
            
            time.sleep(0.1) # 每秒发送10次反馈

        # 5. 设置最终结果
        goal_handle.succeed()
        result = ExecuteTrajectory.Result()
        result.success = True
        result.message = "Trajectory executed successfully."
        self.get_logger().info("Goal succeeded!")
        return result


def main(args=None):
    rclpy.init(args=args)
    g1_action_server = G1ActionServer()
    
    # rclpy.spin()会让节点持续运行，监听并处理所有到来的Action Goal
    rclpy.spin(g1_action_server)

    g1_action_server.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()