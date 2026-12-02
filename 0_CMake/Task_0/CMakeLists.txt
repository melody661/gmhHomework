cmake_minimum_required(VERSION 3.28.3)
project( point_stats LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Analyzer apps/analyzer/main.cpp)
add_executable(Validator apps/validator/main.cpp)

add_library(Core_lib STATIC modules/core/src/point.cpp modules/core/src/vec_math.cpp)
add_library(io_lib STATIC modules/io/src/loader.cpp modules/io/src/printer.cpp)
add_library(stats_lib STATIC modules/stats/src/bounding_box.cpp modules/stats/src/summary.cpp)

target_link_libraries(io_lib PRIVATE Core_lib)
target_link_libraries(stats_lib PRIVATE Core_lib)
target_link_libraries(Analyzer PRIVATE stats_lib io_lib)
target_link_libraries(Validator PRIVATE io_lib)