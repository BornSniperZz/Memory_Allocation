cmake_minimum_required(VERSION 3.16)
project(Memory_Allocation C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=gnu11")

add_executable(Memory_Allocation
        Testing.c
        malloc.c)
