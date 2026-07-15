cmake_minimum_required(VERSION 4.2)
project(init C)
set(CMAKE_C_STANDARD 11)
set (BUILD_SHARED_LIBS OFF)
set (CMAKE_LINKER_FLAGS "-static")



add_executable(init main.c)
