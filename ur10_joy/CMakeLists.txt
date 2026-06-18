cmake_minimum_required(VERSION 3.8)
project(ur10_joy)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

install(
  PROGRAMS
    src/spawner.py
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
