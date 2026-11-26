cmake_minimum_required(VERSION 3.16)
project(libjos VERSION 0.1.0 LANGUAGES C)
add_library(jos src/libjos.c)
target_include_directories(jos PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
