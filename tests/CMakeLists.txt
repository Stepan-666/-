project(tests LANGUAGES CXX)
enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Test)
add_executable(vinyl_test
    vinyl_tests_src/main.cpp
    vinyl_tests_src/vinyl_tests.cpp
    vinyl_tests_src/vinyl_tests.hpp)

target_include_directories(vinyl_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)

add_test(NAME vinyl_test COMMAND vinyl_test)
target_link_libraries(vinyl_test PRIVATE Qt6::Test Qt6::Core vinyl_lib)