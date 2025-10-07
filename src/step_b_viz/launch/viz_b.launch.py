from launch import LaunchDescription
from launch_ros.actions import Node

from launch.actions import DeclareLaunchArgument
from launch.conditions import IfCondition
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare

def generate_launch_description():
    show_rviz = LaunchConfiguration(
        'show_rviz', 
        default='true'
    )
    rviz_config = PathJoinSubstitution([
        FindPackageShare('step_b_viz'), 
        'rviz', 
        'vectors.rviz'
    ])

    # START ALL NODES
    return LaunchDescription([
         DeclareLaunchArgument('show_rviz', default_value='true',
                              description='Start RViz with preloaded config'),

        Node(
            package = 'stepA_qeftser',
            executable = 'step_a',
            name = 'step_a'
            ),

        Node(
            package = 'step_b_colbydallen',
            executable = 'step_b',
            name = 'step_b'
            ),

        Node(
            package='step_b_viz', 
            executable='vector_viz', 
            name='vector_viz'
            ),

        Node(
            package='rviz2',
            executable='rviz2',
            name='rviz2',
            arguments=['-d', rviz_config],
            condition=IfCondition(show_rviz)),
            
    ])