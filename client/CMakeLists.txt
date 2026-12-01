cmake_minimum_required(VERSION 3.10)
project(kyrsah LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network Core)
set(CMAKE_AUTOMOC ON)

add_executable(kyrsah
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
    src/client.cpp
    src/client.hpp
    src/apiclient.cpp
    src/apiclient.hpp)

target_link_libraries(kyrsah PRIVATE Qt6::Widgets Qt6::Gui Qt6::Core Qt6::Network)
