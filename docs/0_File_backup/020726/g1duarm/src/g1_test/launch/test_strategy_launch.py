"""
test_strategy_launch.py
=======================

启动完整的测试环境：
- Mock Executor (模拟 Executor 节点)
- g1_strategy_task
- g1_strategy_interface
"""

from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import TimerAction


def generate_launch_description():
    """生成 Launch 描述"""
    
    # Mock Executor 节点
    mock_executor = Node(
        package='g1_test',
        executable='mock_executor_node.py',
        name='mock_executor',
        output='screen',
        emulate_tty=True
    )
    
    # Strategy Task 节点 (延迟 2 秒启动)
    strategy_task = TimerAction(
        period=2.0,
        actions=[
            Node(
                package='g1_strategy',
                executable='g1_strategy_task',
                name='g1_strategy_task',
                output='screen',
                emulate_tty=True
            )
        ]
    )
    
    # Strategy Interface 节点 (延迟 4 秒启动)
    strategy_interface = TimerAction(
        period=4.0,
        actions=[
            Node(
                package='g1_strategy',
                executable='g1_strategy_interface',
                name='g1_strategy_interface',
                output='screen',
                emulate_tty=True
            )
        ]
    )
    
    return LaunchDescription([
        mock_executor,
        strategy_task,
        strategy_interface
    ])
