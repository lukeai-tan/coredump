cmake_minimum_required(VERSION 3.20)

project(coredump_cpp LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(mini INTERFACE)
add_library(mini::mini ALIAS mini)
target_include_directories(mini INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(mini INTERFACE cxx_std_20)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_pair tests/test_pair.cpp)
    target_link_libraries(test_pair PRIVATE mini::mini)
    if(MSVC)
        target_compile_options(test_pair PRIVATE /W4 /permissive-)
    else()
        target_compile_options(test_pair PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME pair_smoke COMMAND test_pair)
endif()
