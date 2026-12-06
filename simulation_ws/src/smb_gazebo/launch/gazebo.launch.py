from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, ExecuteProcess
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import (
    IfElseSubstitution,
    LaunchConfiguration,
    PathJoinSubstitution,
)
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare

# fix mesh not found
import os
from ament_index_python.packages import get_package_share_directory
from launch.actions import SetEnvironmentVariable

def generate_launch_description():
    # Declare all launch arguments
    declared_arguments = [
        DeclareLaunchArgument(
            "world_file",
            default_value="playground.world",
            description="Path to the world file",
        ),
        DeclareLaunchArgument("x", default_value="0.0"),
        DeclareLaunchArgument("y", default_value="0.0"),
        DeclareLaunchArgument("z", default_value="0.4"),
        DeclareLaunchArgument("yaw", default_value="0.0"),
        DeclareLaunchArgument("paused", default_value="false"),
        DeclareLaunchArgument("use_sim_time", default_value="true"),
        DeclareLaunchArgument("debug", default_value="false"),
        DeclareLaunchArgument("verbose", default_value="false"),
        DeclareLaunchArgument("run_gui", default_value="true"),
    ]

    # Include the existing load.launch.py --> launch another launch file
    load_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource([
            PathJoinSubstitution([
                FindPackageShare("smb_description"),
                "launch",
                "load.launch.py"
            ])
        ])
    )

    # Gzserver
    gzserver = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution(
                [FindPackageShare("ros_gz_sim"), "launch", "gz_sim.launch.py"]
            )
        ),
        launch_arguments={
            "gz_args": [
                "-s ", # server only (headless, meaning no GUI, just run in background) --> run collision, physics, <plugin>
                IfElseSubstitution(
                    LaunchConfiguration("paused"), if_value="", else_value="-r "
                ),
                IfElseSubstitution(
                    LaunchConfiguration("verbose"), if_value="-v4 ", else_value=""
                ),
                LaunchConfiguration("world_file"),
            ],
            "on_exit_shutdown": "true",
        }.items(),
    )

    # Gzclient
    gzclient = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution(
                [FindPackageShare("ros_gz_sim"), "launch", "gz_sim.launch.py"]
            )
        ),
        launch_arguments={
            "gz_args": [
                "-g ", # GUI only, no background computation
                IfElseSubstitution(
                    LaunchConfiguration("verbose"), if_value="-v4 ", else_value=""
                ),
            ],
        }.items(),
        condition=IfCondition(LaunchConfiguration("run_gui")),
    )

    # Spawn robot model
    spawn_robot = Node(
        package="ros_gz_sim",
        executable="create",
        arguments=[
            "-topic", "robot_description",  # Use the topic from load.launch.py
            "-name", "smb",
            "-x", LaunchConfiguration("x"),
            "-y", LaunchConfiguration("y"),
            "-z", LaunchConfiguration("z"),
            "-Y", LaunchConfiguration("yaw"),
        ],
        output="screen",
    )

    # ros_gz_bridge config
    ros_gz_bridge_config = PathJoinSubstitution([
        FindPackageShare("smb_gazebo"), "config", "smb_gz_bridge.yaml"
    ])

    ros_gz_bridge = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([
                FindPackageShare("ros_gz_bridge"), "launch", "ros_gz_bridge.launch.py"
            ])
        ),
        launch_arguments={
            "bridge_name": "ros_gz_bridge",
            "config_file": ros_gz_bridge_config,
        }.items(),
    )

    # TASK3: add smb_tf_publisher
    smb_publisher = Node(
        package='smb_gazebo',     # Your C++ package name
        executable='smb_tf_publisher',      # Name of the C++ executable defined in CMakeLists
        name='smb_tf_publisher',
        output='screen',
        parameters=[{'use_sim_time': True}]
    )

    # add mesh path
    pkg_share = get_package_share_directory('smb_description')
    
    # This automatically feeds the install space directory directly to Gazebo
    set_gz_resource_path = SetEnvironmentVariable(
        name='GZ_SIM_RESOURCE_PATH', # Use 'GAZEBO_MODEL_PATH' if on Gazebo Classic
        value=os.path.dirname(pkg_share) # Points to the global 'share' folder
    )

    return LaunchDescription(
        declared_arguments
        + [
            set_gz_resource_path,
            load_launch,
            gzserver,
            gzclient,
            spawn_robot,
            ros_gz_bridge,
            smb_publisher,
        ]
    )