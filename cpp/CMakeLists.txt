cmake_minimum_required(VERSION 3.20)

project(coredump_cpp LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
add_subdirectory(stdlib/pair)

if(BUILD_TESTING)
    add_executable(test_lru_cache data-structures/test_lru_cache.cpp)
    target_compile_features(test_lru_cache PRIVATE cxx_std_20)
    if(MSVC)
        target_compile_options(test_lru_cache PRIVATE /W4 /permissive-)
    else()
        target_compile_options(test_lru_cache PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME lru_cache COMMAND test_lru_cache)
endif()
