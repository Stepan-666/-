add_executable(json_test
    main.cpp
    test_json.cpp
    test_json.hpp
)
target_include_directories(json_test PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(json_test PRIVATE vinyl_core Qt6::Test Qt6::Core)
add_test(NAME json_test COMMAND json_test)
