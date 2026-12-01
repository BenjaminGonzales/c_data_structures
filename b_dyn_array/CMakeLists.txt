cmake_minimum_required(VERSION 4.0)
project(b_dyn_array C)

set(CMAKE_C_STANDARD 23)

add_library(b_dyn_array STATIC b_dynamic_array.c)
