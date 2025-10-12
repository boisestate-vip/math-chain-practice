cmake_minimum_required(VERSION 3.8)
project(stepc_bradyward)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

add_executable(step_c src/step_c.cpp)
ament_target_dependencies(step_c rclcpp geometry_msgs)

install(TARGETS
   step_c
   DESTINATION lib/${PROJECT_NAME})

ament_package()
