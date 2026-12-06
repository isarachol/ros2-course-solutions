# ROS2 Self-Learning Exercises
Source: ["Programming for Robotics - ROS" course offered at ETH Zurich](https://rsl.ethz.ch/education-students/lectures/ros.html)

This repository consists of three colcon workspaces: sensor_ws, simulation_ws, and rrt_path_planner_ws. All packages are ROS2 C++ packages. This repository uses ROS2 Jazzy docker provided by ETH in Programming for Robotics course. 

## sensor_ws
Objective: explore how to use ros2 bag to record and analyze sensor data, add timestamps to unstamped data, and perform approximate synchronization
- data_curator: 
    - `msg/`: custom msg `Float32Enhanced.msg`
    - `src/range_clipper_node.cpp`: subscribes to laser data topic, adds upper limit to the data, publishes the clipped data
    - `src/laser_repub_node.cpp`: subscribes to laser data topic, convert `Float32` to custom message `Float32Enhanced` and republish
    - `src/sensor_sync_node.cpp`: subscribes to the `laser_repub_topic` and `tank_pressure` which are published at different frequency, synchronize them, and republish the product between the two data at fixed frequency.

## simulation_ws
Objective: learn how to define wheeled robot using URDF and simplify them using xacro, spawn in Gazebo simulation, and use TF to define global pose
- smb_description: 
    - `urdf/`: all URDF (xacro) files
- smb_gazebo: define 
    - `world/`: define geometry of simulation world in Gazebo
    - `src/smb_tf_publisher.cpp`: finds transformation between robot's `BASE` link and `gps_link` position (global pose) using `lookupTransform` method in `tf2_ros::Buffer` class, calculates transformation from global origin `map` to `BASE`, and publishes the transform on `/tf`

## rrt_path_planner_ws
Objective: implement ROS parameter and action server-client for rrt (rapid-exploring random tree) planning algorithm
- rrt_path_planner: 
    - `action/`: custom action `PlanPath.action`
    - `config/params.yaml`: ROS2 parameter for start and goal position (2D)
    - `include/rrt_path_planner/rrt_planner.h`: rrt algorithm (input: start, stop, rrt hyperparameter; output: vector of 2D points)
    - `src/planning_action_client.cpp`: get start and goal parameters and send to server, listens to feedback, and publish whether result is successful
    - `src/planning_action_server.cpp`: receive request from client, call planner to get path, update path at fixed frequency (feedback), return final path or abort if no path found