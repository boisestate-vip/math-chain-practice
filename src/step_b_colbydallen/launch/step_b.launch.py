from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    # START ALL NODES
    return LaunchDescription([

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
            
    ])