from launch import LaunchDescription
from launch_ros.actions import Node


# Function that creates launch file for radio model with dummy data
def generate_launch_description():

    return LaunchDescription([
        Node(
            package='radio_model',
            executable='radio',
            name='radio',
            parameters=[{
                'elipse_a': 1.0,
                'elipse_b': 1.0,
                'elipse_offset_x': 0.0
            }]
        )
    ])
