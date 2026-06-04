cmake_minimum_required(VERSION 3.10)
project(03-memory-bug C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -fsanitize=address")
set(CMAKE_BUILD_TYPE Debug)

add_executable(main main.c)
