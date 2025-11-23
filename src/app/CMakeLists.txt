cmake_minimum_required(VERSION 3.15)
project(app)
find_package(ament_cmake REQUIRED)

# Install launch files
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

# Install config files (Assuming config is at root of workspace/src/app level in your image, 
# or mapped from top level. Adjust path as necessary)
install(DIRECTORY ../../config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()