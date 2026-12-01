cmake_minimum_required(VERSION 4.0)
project(practice C)

set(CMAKE_C_STANDARD 23)

add_library(practice STATIC quicksort.c)
