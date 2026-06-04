cmake_minimum_required(VERSION 3.10)
project(06-cmake-project-debug C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall")
set(CMAKE_BUILD_TYPE Debug)

# 添加源文件
add_executable(main src/main.c src/math_utils.c src/string_utils.c)

# 添加头文件搜索路径
target_include_directories(main PRIVATE src)
