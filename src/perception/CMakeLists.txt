cmake_minimum_required(VERSION 3.15)
project(perception)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)
find_package(interfaces REQUIRED) # Custom messages
find_package(common REQUIRED)     # Our common library

# Optional: Find TensorRT (Pseudo-code, adjust paths for Jetson specifics if not in standard path)
# find_library(NVINFER_LIB nvinfer)
# include_directories(/usr/include/aarch64-linux-gnu) # Standard Jetson include path

include_directories(include)

# 1. Inference Library
add_library(infer_lib
  src/infer.cpp
)
# Link OpenCV and TensorRT (if enabled) to the library
target_link_libraries(infer_lib ${OpenCV_LIBS}) 
# target_link_libraries(infer_lib ${NVINFER_LIB}) # Uncomment when running on Jetson

# 2. Detector Node Executable
add_executable(detector_node
  src/detector_node.cpp
)

# Link everything to the node
target_link_libraries(detector_node
  infer_lib
)

ament_target_dependencies(detector_node
  rclcpp
  sensor_msgs
  cv_bridge
  interfaces
  common
)

install(TARGETS detector_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include
)

ament_package()