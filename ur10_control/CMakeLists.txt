cmake_minimum_required(VERSION 3.8)
project(ur10_control)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(moveit_ros_planning_interface REQUIRED)
find_package(ur10_interfaces REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)

add_executable(ur10_commander src/ur10_commander.cpp)
ament_target_dependencies(ur10_commander rclcpp example_interfaces moveit_ros_planning_interface ur10_interfaces)

install(TARGETS
  ur10_commander
DESTINATION lib/${PROJECT_NAME}/
)

ament_package()
