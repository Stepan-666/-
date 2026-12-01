cmake_minimum_required(VERSION 3.10)
project(kyrsah LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Network Widgets Test)
enable_testing()
add_library(vinyl_lib server/src/vinyl.cpp server/src/vinyl.hpp)
target_link_libraries(vinyl_lib PRIVATE Qt6::Core)
add_subdirectory(client)
add_subdirectory(server)
add_subdirectory(tests)


