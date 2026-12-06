cmake_minimum_required(VERSION 3.5)
project(smb_gazebo)

# Set C++ standard (optional if no C++ code)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(ros_gz_sim REQUIRED)  # For Gazebo integration
find_package(nav_msgs REQUIRED) # For subscribing to nav2 msgs
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)

# Add executable for the tf publisher node
add_executable(smb_tf_publisher src/smb_tf_publisher.cpp)
ament_target_dependencies(
  smb_tf_publisher
  geometry_msgs
  rclcpp
  tf2
  tf2_ros
  nav_msgs
  tf2_geometry_msgs
)


# Export dependencies (BEFORE ament_package!)
ament_export_dependencies(ros_gz_sim)

# Declare ament package (MUST BE LAST!)
ament_package()

# Install launch/config/world files
install(
  DIRECTORY launch config worlds
  DESTINATION share/${PROJECT_NAME}
)

install(
  TARGETS smb_tf_publisher
  DESTINATION lib/${PROJECT_NAME}
)