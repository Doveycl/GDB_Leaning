cmake_minimum_required(VERSION 3.10)
project(05-multithread-debug CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -pthread")
set(CMAKE_BUILD_TYPE Debug)

add_executable(main main.cpp)
target_link_libraries(main pthread)
