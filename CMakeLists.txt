cmake_minimum_required(VERSION 4.3.0)
project(my-rogue-like-c C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(board src/board.c
    include/board.h)
target_include_directories(board PRIVATE include)
target_compile_options(board PRIVATE -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined) 
target_link_options(board PRIVATE -fsanitize=address,undefined)