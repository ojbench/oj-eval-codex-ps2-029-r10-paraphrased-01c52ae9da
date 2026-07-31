cmake_minimum_required(VERSION 3.16)
project(problem_029 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(code
    main.c
    mm.c
    memlib.c
)

target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

