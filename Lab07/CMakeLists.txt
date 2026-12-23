cmake_minimum_required(VERSION 3.20)
project(Lab07 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tcp_server TCP.cpp)
add_executable(tcp_client client.cpp)

if(WIN32)
    target_link_libraries(tcp_server PRIVATE ws2_32)
    target_link_libraries(tcp_client PRIVATE ws2_32)
endif()
