cmake_minimum_required(VERSION 3.10)
project(kyrsah LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Network Test)

enable_testing()

option(ENABLE_COVERAGE "Build core and tests with coverage flags" ON)

add_library(vinyl_core
    src/vinyl.cpp
    src/vinyl.hpp
    src/catalog.cpp
    src/catalog.hpp
)
target_include_directories(vinyl_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(vinyl_core PUBLIC Qt6::Core)

add_executable(kyrsah
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
    src/apiclient.cpp
    src/apiclient.hpp)

target_compile_definitions(vinyl_core PUBLIC CATALOG_PATH="${CMAKE_CURRENT_SOURCE_DIR}/catalog.json")

target_link_libraries(kyrsah PRIVATE vinyl_core Qt6::Widgets Qt6::Gui Qt6::Network)
configure_file(catalog.json catalog.json COPYONLY)

add_subdirectory(test)

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(vinyl_core PRIVATE --coverage -O0 -g)
    foreach(test_target vinyl_test catalog_test json_test kyrsah)
        target_compile_options(${test_target} PRIVATE --coverage -O0 -g)
        target_link_options(${test_target} PRIVATE --coverage)
    endforeach()
endif()



