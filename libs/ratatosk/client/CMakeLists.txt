add_library(ratatosk_client STATIC client.cpp)
add_library(ratatosk::client ALIAS ratatosk_client)
target_include_directories(ratatosk_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
