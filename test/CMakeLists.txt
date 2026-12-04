project(tests LANGUAGES CXX)
enable_testing()

find_package(Qt6 REQUIRED COMPONENTS Test)
add_subdirectory(vinyl_test_src)
add_subdirectory(catalog_test_src)
add_subdirectory(json_test_src)

target_include_directories(vinyl_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../server/src)