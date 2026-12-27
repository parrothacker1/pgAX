add_subdirectory(server)
add_subdirectory(client)

add_library(pgax_network STATIC network.cpp)
add_library(pgax::network ALIAS pgax_network)
target_include_directories(pgax_network PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(pgax_network PRIVATE pgax::network::server pgax::network::client pgax::utils::logger)
