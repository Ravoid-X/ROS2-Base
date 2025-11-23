cmake_minimum_required(VERSION 3.15)
project(planner)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(common REQUIRED)
find_package(ompl REQUIRED) # Make sure ros-humble-ompl is installed

include_directories(include)

# Executable
add_executable(planner_node
  src/planner_node.cpp
  src/algorithm/ompl_adapter.cpp
  src/algorithm/manual_astar.cpp
)

# Link OMPL and Common
target_link_libraries(planner_node
  ${OMPL_LIBRARIES}
)

ament_target_dependencies(planner_node
  rclcpp
  geometry_msgs
  nav_msgs
  common
)

# Explicitly include OMPL headers
target_include_directories(planner_node PUBLIC ${OMPL_INCLUDE_DIRS})

install(TARGETS planner_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)

ament_package()