cmake_minimum_required(VERSION 3.20)

project(vehicle_training LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)
option(USE_ASAN "Build with sanitizers" OFF)
if(USE_ASAN)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all)
    add_link_options(-fsanitize=address,undefined)
endif()

option(USE_TSAN "Build with thread sanitizer" OFF)
if(USE_TSAN)
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
endif()

add_library(vehicle STATIC src/can_frame.cpp src/speed_signal.cpp src/average_speed.cpp src/startup_frames.cpp src/frame_queue.cpp src/can_socket.cpp)
target_include_directories(vehicle PUBLIC include)

add_executable(frame_demo app/frame_demo.cpp)
target_link_libraries(frame_demo PRIVATE vehicle)

add_executable(speed_demo app/speed_demo.cpp)
target_link_libraries(speed_demo PRIVATE vehicle)

find_package(Threads REQUIRED)

add_executable(thread_demo app/thread_demo.cpp)
target_link_libraries(thread_demo PRIVATE Threads::Threads)

add_executable(queue_demo app/queue_demo.cpp)
target_link_libraries(queue_demo PRIVATE vehicle Threads::Threads)

add_executable(display_demo app/display_demo.cpp)
target_link_libraries(display_demo PRIVATE vehicle Threads::Threads)

add_executable(can_send app/can_send.cpp)
target_link_libraries(can_send PRIVATE vehicle)

add_executable(can_receive app/can_receive.cpp)
target_link_libraries(can_receive PRIVATE vehicle)

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(vehicle_tests tests/can_frame_test.cpp tests/speed_signal_test.cpp tests/average_speed_test.cpp tests/startup_frames_test.cpp tests/frame_queue_test.cpp)
target_link_libraries(vehicle_tests PRIVATE vehicle GTest::gtest_main)
gtest_discover_tests(vehicle_tests)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(speed_window app/speed_window.cpp)
target_link_libraries(speed_window PRIVATE vehicle Qt6::Widgets Threads::Threads)
