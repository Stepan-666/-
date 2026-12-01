add_executable(vinyl_test
    main.cpp
    vinyl_test.cpp
    vinyl_test.hpp
)
target_include_directories(vinyl_test PRIVATE ../../server/src)
target_link_libraries(vinyl_test PRIVATE Qt6::Test Qt6::Core vinyl_server_lib)
add_test(NAME vinyl_test COMMAND vinyl_test)

