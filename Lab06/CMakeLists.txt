cmake_minimum_required(VERSION 3.20)
project(Lab06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lab06 main.cpp)

target_compile_options(lab06 PRIVATE -fcoroutines)
target_link_libraries(lab06 PRIVATE Threads::Threads)

