add_executable(catalog_test
    main.cpp
    test_catalog.cpp
    test_catalog.hpp
)
target_include_directories(catalog_test PRIVATE ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(catalog_test PRIVATE vinyl_core Qt6::Test Qt6::Core)
add_test(NAME catalog_test COMMAND catalog_test)
