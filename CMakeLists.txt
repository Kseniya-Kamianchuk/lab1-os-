cmake_minimum_required(VERSION 3.10)
project(Lab1 CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(Creator creator.cpp)
add_executable(Reporter reporter.cpp)
add_executable(Main main.cpp)