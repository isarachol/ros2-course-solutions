import launch
import launch_ros.actions
from launch.actions import ExecuteProcess

def generate_launch_description():
    return launch.LaunchDescription([
        launch_ros.actions.Node(
            package='data_curator',     # Your C++ package name
            executable='range_publisher',      # Name of the C++ executable defined in CMakeLists
            name='range_publisher_node',
            output='screen'
        ),
        launch_ros.actions.Node(
            package='data_curator',     # Your C++ package name
            executable='laser_repub_node',      # Name of the C++ executable defined in CMakeLists
            name='laser_repub_node',
            output='screen',
            parameters=[{'use_sim_time': True}]
        ),
        ExecuteProcess(
        cmd=['ros2', 'bag', 'record', '-o', 'launch_bag_task3_1_3', '/clock', '--all'], #'/topic1', '/topic2'],
        # Use '--all' instead of specific topics if you want to record everything
        output='screen')
    ])