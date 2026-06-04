cmake_minimum_required(VERSION 3.10)
project(04-cpp-class-debug CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall")
set(CMAKE_BUILD_TYPE Debug)

add_executable(main main.cpp)
