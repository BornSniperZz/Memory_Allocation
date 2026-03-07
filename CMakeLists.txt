cmake_minimum_required(VERSION 3.16)
project(Memory_Allocation C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(Memory_Allocation
        testing.c
        malloc.c)