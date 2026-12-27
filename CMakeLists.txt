cmake_minimum_required(VERSION 4.3.0)
project(game-of-life C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(game src/main.c
    src/board.c
    include/board.h
    include/simulation.h
    src/simulation.c
    include/log.h
    include/render.h
    src/render.c
    include/patterns.h
    src/patterns.c)
target_include_directories(game PRIVATE include)
target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined) 
target_link_options(game PRIVATE -fsanitize=address,undefined)