cmake_minimum_required(VERSION 3.5...4.0.0)
# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(CppCmdArgs VERSION 1.0.0 LANGUAGES CXX)

#the test
add_executable(the_test "test.cpp")

