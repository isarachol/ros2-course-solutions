cmake_minimum_required(VERSION 3.8)
project(data_curator) # defines ${PROJECT_NAME}

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(message_filters REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Custom Msg
set(msg_files
  "msg/Float32Enhanced.msg"
)

rosidl_generate_interfaces(${PROJECT_NAME}
  ${msg_files}
  DEPENDENCIES std_msgs # because this msg file needs std_msgs
)

add_executable(range_clipper src/range_clipper_node.cpp)
ament_target_dependencies(range_clipper rclcpp std_msgs)
# rosidl_get_typesupport_target(range_clipper  ${PROJECT_NAME} rosidl_typesupport_cpp)

add_executable(laser_repub_node src/laser_repub_node.cpp)
ament_target_dependencies(laser_repub_node rclcpp std_msgs)

add_executable(sensor_sync_node src/sensor_sync_node.cpp)
ament_target_dependencies(sensor_sync_node rclcpp std_msgs message_filters sensor_msgs)

ament_export_dependencies(rosidl_default_runtime)

install(TARGETS
  range_clipper
  laser_repub_node
  sensor_sync_node
  DESTINATION lib/${PROJECT_NAME})

# Install launch files.
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME})

rosidl_get_typesupport_target(cpp_typesupport_target  ${PROJECT_NAME} rosidl_typesupport_cpp)

target_link_libraries(laser_repub_node "${cpp_typesupport_target}")
target_link_libraries(sensor_sync_node "${cpp_typesupport_target}")

ament_package()
