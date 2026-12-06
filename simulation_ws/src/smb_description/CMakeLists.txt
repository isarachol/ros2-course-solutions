cmake_minimum_required(VERSION 3.5)
project(smb_description)

# Find required packages
find_package(ament_cmake REQUIRED)
find_package(xacro REQUIRED)
find_package(urdf REQUIRED)

# Install launch and URDF files
install(
  DIRECTORY launch urdf
  DESTINATION share/${PROJECT_NAME}
)

# Export dependencies
ament_export_dependencies(xacro urdf)

# Declare the package
ament_package()

