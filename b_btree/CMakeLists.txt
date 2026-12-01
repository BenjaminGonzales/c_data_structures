cmake_minimum_required(VERSION 4.0)
project(b_btree C)

set(CMAKE_C_STANDARD 23)

add_library(b_btree SHARED btree.c)
