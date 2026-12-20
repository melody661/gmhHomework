cmake_minimum_required(VERSION 3.10)
project(Task_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED COMPONENTS core imgproc)

# homework3-1 没有扩展名，CMake 默认不会把它识别为 C++ 源文件。
# 复制为构建目录下的 .cpp 再参与编译，原文件保持不变。
configure_file(homework3-1 ${CMAKE_CURRENT_BINARY_DIR}/homework3-1.cpp COPYONLY)

add_library(armor_detector_impl SHARED
    ${CMAKE_CURRENT_BINARY_DIR}/homework3-1.cpp
)
target_include_directories(armor_detector_impl PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(armor_detector_impl PRIVATE ${OpenCV_LIBS})
