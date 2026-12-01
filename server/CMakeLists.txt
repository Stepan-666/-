project(vinyl_server LANGUAGES CXX)

add_library(vinyl_server_lib
    src/vinyl.cpp
    src/catalog.cpp
    src/vinyl.hpp
    src/catalog.hpp)
    
target_include_directories(vinyl_server_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(vinyl_server_lib PRIVATE Qt6::Core)
add_executable(kyrsah_server src/main.cpp src/server.cpp src/server.hpp)
target_link_libraries(kyrsah_server PRIVATE vinyl_server_lib Qt6::Core Qt6::Network)
configure_file(src/catalog.json catalog.json COPYONLY)
