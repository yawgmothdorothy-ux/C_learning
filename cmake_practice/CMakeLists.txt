cmake_minimum_required(VERSION 3.16)

project(CMakePractice LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(math_utils STATIC math_uilis.cpp)

target_include_directories(math_utils PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(hello main.cpp)

target_link_libraries(hello PRIVATE math_utils)
