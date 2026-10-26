cmake_minimum_required(VERSION 3.16)
project(OpenCVPractice LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenCV REQUIRED COMPONENTS core imgcodecs highgui imgproc)

add_executable(opencv_test test.cpp)

target_include_directories(opencv_test PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(opencv_test PRIVATE ${OpenCV_LIBS})

# 作业二：HSV 红色筛选、闭运算、轮廓包围框与结果保存。
add_executable(red_cup red_cup.cpp)
target_include_directories(red_cup PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(red_cup PRIVATE ${OpenCV_LIBS})

add_executable(red_cup_retest red_cup_retest.cpp)
target_include_directories(red_cup_retest PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(red_cup_retest PRIVATE ${OpenCV_LIBS})
