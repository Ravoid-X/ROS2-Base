import os
from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import ExecuteProcess, DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node

def generate_launch_description():
    
    # Argument to specify the vehicle model (e.g., iris, plane)
    vehicle_arg = DeclareLaunchArgument(
        'vehicle', default_value='iris',
        description='Vehicle model for PX4 SITL'
    )

    # 1. Start Micro XRCE-DDS Agent (Required for ROS 2 <-> PX4 communication)
    # Assumes MicroXRCEAgent is installed and in PATH
    micro_dds_agent = ExecuteProcess(
        cmd=['MicroXRCEAgent', 'udp4', '-p', '8888'],
        output='screen'
    )

    # 2. Start PX4 SITL (Simulating the flight controller)
    # This usually requires running a PX4 script directly or via their launch files.
    # Here we use a generic ExecuteProcess as an example wrapper.
    px4_sitl = ExecuteProcess(
        cmd=['make', 'px4_sitl', 'gazebo-classic_iris'],
        cwd=os.path.expanduser('~/PX4-Autopilot'), # Adjust path as needed
        output='screen'
    )

    # 3. Static TF transform (World -> Map -> Base Link)
    static_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        arguments=['0', '0', '0', '0', '0', '0', 'map', 'odom']
    )

    return LaunchDescription([
        vehicle_arg,
        micro_dds_agent,
        # px4_sitl, # Uncomment if you want to launch PX4 automatically
        static_tf
    ])