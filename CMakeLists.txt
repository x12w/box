cmake_minimum_required(VERSION 3.16)

project(BOX VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(run_box src/main.cpp)
add_library(boxlib src/box.cpp)

target_link_libraries(run_box boxlib)
target_include_directories(boxlib PUBLIC include)
