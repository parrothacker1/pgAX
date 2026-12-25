add_library(pgax_server STATIC server.cpp)
add_library(pgax::network::server ALIAS pgax_server)
target_include_directories(pgax_server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
