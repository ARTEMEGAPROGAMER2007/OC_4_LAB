cmake_minimum_required(VERSION 3.20)
project(OC_Lab4 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(first SHARED library.c)
add_library(second SHARED library.c)
target_compile_definitions(second PRIVATE SECOND)
set_target_properties(first second PROPERTIES PREFIX "")

add_executable(program1 program1.c commands.h)
target_link_libraries(program1 PRIVATE first)

add_executable(program2 program2.c commands.h)
add_dependencies(program2 first second)
