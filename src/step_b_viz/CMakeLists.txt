cmake_minimum_required(VERSION 3.8)
project(step_b_viz)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)

add_executable(vector_viz src/vector_viz.cpp)
ament_target_dependencies(vector_viz rclcpp geometry_msgs visualization_msgs)

# Install the C++ node(s) (binary)
install(TARGETS vector_viz
   DESTINATION lib/${PROJECT_NAME})

# Install runtime resources
install(DIRECTORY launch rviz
   DESTINATION share/${PROJECT_NAME})

ament_package()

