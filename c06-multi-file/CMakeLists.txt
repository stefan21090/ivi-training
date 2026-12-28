cmake_minimum_required(VERSION 3.20)

project(vehicle_training LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(vehicle STATIC src/can_frame.cpp src/speed_signal.cpp)
target_include_directories(vehicle PUBLIC include)

add_executable(frame_demo app/frame_demo.cpp)
target_link_libraries(frame_demo PRIVATE vehicle)

add_executable(speed_demo app/speed_demo.cpp)
target_link_libraries(speed_demo PRIVATE vehicle)
