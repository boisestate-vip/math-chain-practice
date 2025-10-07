cmake_minimum_required(VERSION 3.8)
project(step_b_colbydallen)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(step_b src/step_b.cpp)          
ament_target_dependencies(step_b rclcpp geometry_msgs)

# Install the C++ node(s) (binary)
install(TARGETS step_b
   DESTINATION lib/${PROJECT_NAME})

# Install runtime resources
install(DIRECTORY launch
   DESTINATION share/${PROJECT_NAME})

ament_package()

