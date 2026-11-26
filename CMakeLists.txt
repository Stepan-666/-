cmake_minimum_required(VERSION 3.10)
project(kyrsah LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui Core)

add_library(vinyl_lib
    src/vinyl.cpp
    src/catalog.cpp
    src/vinyl.hpp
    src/catalog.hpp)

target_link_libraries(vinyl_lib PRIVATE Qt6::Core)

add_executable(kyrsah
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp)

target_link_libraries(kyrsah PRIVATE vinyl_lib Qt6::Widgets Qt6::Gui)
add_subdirectory(tests)