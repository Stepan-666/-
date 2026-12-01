project(tests LANGUAGES CXX)
enable_testing()

add_subdirectory(vinyl_test_src)
find_package(Qt6 REQUIRED COMPONENTS Test)

target_include_directories(vinyl_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../server/src)