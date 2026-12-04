add_executable(vinyl_test
    main.cpp
    test_vinyl.cpp
    test_vinyl.hpp
)
target_include_directories(vinyl_test PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(vinyl_test PRIVATE vinyl_core Qt6::Test Qt6::Core)
add_test(NAME vinyl_test COMMAND vinyl_test)