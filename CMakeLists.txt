cmake_minimum_required(VERSION 3.10)

# Name your project
project(OpenCV_Test)

# Find the OpenCV installation on your Windows machine
find_package(OpenCV REQUIRED)

# Include the OpenCV headers
include_directories(${OpenCV_INCLUDE_DIRS})

# Create the executable from your main.cpp file
add_executable(VirtualMouse main.cpp)

# Link the OpenCV libraries to your executable
target_link_libraries(VirtualMouse ${OpenCV_LIBS})