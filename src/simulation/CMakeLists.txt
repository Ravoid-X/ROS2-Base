cmake_minimum_required(VERSION 3.15)
project(simulation)

find_package(ament_cmake REQUIRED)

# Install launch files
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

# Install shell hooks
install(PROGRAMS hooks/px4_sitl_bridge.sh
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY worlds
  DESTINATION share/${PROJECT_NAME}
)

ament_package()