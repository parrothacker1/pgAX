add_library(ratatosk_server STATIC server.cpp)
add_library(ratatosk::server ALIAS ratatosk_server)
target_include_directories(ratatosk_server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
