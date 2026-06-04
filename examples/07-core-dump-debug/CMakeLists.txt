cmake_minimum_required(VERSION 3.10)
project(07-core-dump-debug C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall")
set(CMAKE_BUILD_TYPE Debug)

add_executable(main main.c)
