from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='tomato_perception',
            executable='perception_node',
            name='perception_node',
            output='screen',
        ),
        Node(
            package='tomato_executor',
            executable='executor_node',
            name='executor_node',
            output='screen',
        )
    ])
