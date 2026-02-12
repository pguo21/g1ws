#!/usr/bin/env python3
"""
测试G1 MoveIt2系统
发送简单的轨迹命令到G1控制器
"""

import rclpy
from rclpy.node import Node
from rclpy.action import ActionClient
from control_msgs.action import FollowJointTrajectory
from trajectory_msgs.msg import JointTrajectory, JointTrajectoryPoint
from builtin_interfaces.msg import Duration
import sys


class TrajectoryTestClient(Node):
    def __init__(self):
        super().__init__('trajectory_test_client')
        
        self.get_logger().info('初始化轨迹测试客户端...')
        
        self._action_client = ActionClient(
            self,
            FollowJointTrajectory,
            'g1_upper_body_controller/follow_joint_trajectory'
        )
        
        self.get_logger().info('等待action服务器...')
        if not self._action_client.wait_for_server(timeout_sec=10.0):
            self.get_logger().error('Action服务器未响应！请确保G1控制器正在运行。')
            sys.exit(1)
        
        self.get_logger().info('Action服务器已连接！')

    def send_test_trajectory(self, test_type='left_arm'):
        """发送测试轨迹"""
        
        goal = FollowJointTrajectory.Goal()
        
        if test_type == 'left_arm':
            # 左臂简单运动
            goal.trajectory.joint_names = [
                'left_shoulder_pitch_joint',
                'left_shoulder_roll_joint',
                'left_elbow_joint'
            ]
            
            # 初始位置
            point1 = JointTrajectoryPoint()
            point1.positions = [0.0, 0.3, -0.3]
            point1.time_from_start = Duration(sec=2)
            
            # 中间位置
            point2 = JointTrajectoryPoint()
            point2.positions = [0.5, 0.5, -0.8]
            point2.time_from_start = Duration(sec=4)
            
            # 返回
            point3 = JointTrajectoryPoint()
            point3.positions = [0.0, 0.3, -0.3]
            point3.time_from_start = Duration(sec=6)
            
            goal.trajectory.points = [point1, point2, point3]
            
        elif test_type == 'right_arm':
            # 右臂简单运动
            goal.trajectory.joint_names = [
                'right_shoulder_pitch_joint',
                'right_shoulder_roll_joint',
                'right_elbow_joint'
            ]
            
            point1 = JointTrajectoryPoint()
            point1.positions = [0.0, -0.3, -0.3]
            point1.time_from_start = Duration(sec=2)
            
            point2 = JointTrajectoryPoint()
            point2.positions = [0.5, -0.5, -0.8]
            point2.time_from_start = Duration(sec=4)
            
            point3 = JointTrajectoryPoint()
            point3.positions = [0.0, -0.3, -0.3]
            point3.time_from_start = Duration(sec=6)
            
            goal.trajectory.points = [point1, point2, point3]
            
        elif test_type == 'waist':
            # 腰部运动
            goal.trajectory.joint_names = [
                'waist_yaw_joint',
                'waist_pitch_joint'
            ]
            
            point1 = JointTrajectoryPoint()
            point1.positions = [0.3, 0.0]
            point1.time_from_start = Duration(sec=2)
            
            point2 = JointTrajectoryPoint()
            point2.positions = [-0.3, 0.0]
            point2.time_from_start = Duration(sec=4)
            
            point3 = JointTrajectoryPoint()
            point3.positions = [0.0, 0.0]
            point3.time_from_start = Duration(sec=6)
            
            goal.trajectory.points = [point1, point2, point3]
        
        self.get_logger().info(f'发送{test_type}测试轨迹...')
        
        # 发送目标
        send_goal_future = self._action_client.send_goal_async(
            goal,
            feedback_callback=self.feedback_callback
        )
        
        rclpy.spin_until_future_complete(self, send_goal_future)
        
        goal_handle = send_goal_future.result()
        
        if not goal_handle.accepted:
            self.get_logger().error('目标被拒绝！')
            return
        
        self.get_logger().info('目标已接受，执行中...')
        
        # 等待结果
        get_result_future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self, get_result_future)
        
        result = get_result_future.result().result
        
        if result.error_code == FollowJointTrajectory.Result.SUCCESSFUL:
            self.get_logger().info('✓ 轨迹执行成功！')
        else:
            self.get_logger().error(f'✗ 轨迹执行失败，错误码: {result.error_code}')

    def feedback_callback(self, feedback_msg):
        """接收执行反馈"""
        feedback = feedback_msg.feedback
        if len(feedback.error.positions) > 0:
            max_error = max(abs(e) for e in feedback.error.positions)
            self.get_logger().info(f'最大误差: {max_error:.4f} rad')


def main(args=None):
    rclpy.init(args=args)
    
    client = TrajectoryTestClient()
    
    print("\n" + "="*60)
    print("G1 MoveIt2 轨迹测试")
    print("="*60)
    print("\n选择测试:")
    print("  1. 左臂运动")
    print("  2. 右臂运动")
    print("  3. 腰部运动")
    print("  q. 退出")
    
    while True:
        choice = input("\n请选择 [1-3/q]: ").strip()
        
        if choice == 'q':
            break
        elif choice == '1':
            client.send_test_trajectory('left_arm')
        elif choice == '2':
            client.send_test_trajectory('right_arm')
        elif choice == '3':
            client.send_test_trajectory('waist')
        else:
            print("无效选择")
    
    client.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()
