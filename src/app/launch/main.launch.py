import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    
    # Paths to config
    config_dir = os.path.join(get_package_share_directory('app'), 'config')
    global_config = os.path.join(config_dir, 'global.yaml')
    control_config = os.path.join(config_dir, 'control.yaml')
    perception_config = os.path.join(config_dir, 'perception.yaml')

    # Simulation argument
    sim_mode_arg = DeclareLaunchArgument(
        'sim_mode', default_value='true',
        description='Run in simulation mode (SITL)'
    )

    # Nodes
    planner_node = Node(
        package='planner',
        executable='planner_node',
        name='planner_node',
        parameters=[control_config, global_config],
        output='screen'
    )

    detector_node = Node(
        package='perception',
        executable='detector_node',
        name='detector_node',
        parameters=[perception_config],
        output='screen'
    )

    # Simulation Logic (Conditional inclusion)
    # Note: Logic to load simulation launch if sim_mode is true would go here
    # For brevity, we just launch the functional nodes.

    return LaunchDescription([
        sim_mode_arg,
        planner_node,
        detector_node
    ])