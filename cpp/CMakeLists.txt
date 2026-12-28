cmake_minimum_required(VERSION 3.20)

project(coredump_cpp LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
add_subdirectory(standard-library/pair)
