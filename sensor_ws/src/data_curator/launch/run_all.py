import os

import launch
import launch_ros.actions
from launch.actions import ExecuteProcess
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    package_dir = get_package_share_directory('data_curator')
    bag_file_path = os.path.join(package_dir, '/bags/testbag')

    return launch.LaunchDescription([
        ExecuteProcess(
                cmd=['ros2', 'bag', 'play', '--clock', '10000', bag_file_path], #'/topic1', '/topic2'],
                # Use '--all' instead of specific topics if you want to record everything
                output='screen'),
        launch_ros.actions.Node(
            package='data_curator',     # Your C++ package name
            executable='laser_repub_node',      # Name of the C++ executable defined in CMakeLists
            name='laser_repub_node',
            output='screen',
            parameters=[{'use_sim_time': True}]
        ),
        launch_ros.actions.Node(
            package='data_curator',     # Your C++ package name
            executable='sensor_sync_node',      # Name of the C++ executable defined in CMakeLists
            name='sensor_sync_node',
            output='screen',
            parameters=[{'use_sim_time': True}]
        ),
        ExecuteProcess(
        cmd=['ros2', 'bag', 'record', '-o', 'src/data_curator/bags/launch_testbag_laser_repub_noRangeNode_1', '--all'], #'/topic1', '/topic2'],
        # Use '--all' instead of specific topics if you want to record everything
        output='screen')
    ])