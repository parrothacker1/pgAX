add_library(pgax_client STATIC client.cpp)
add_library(pgax::network::client ALIAS pgax_client)
target_include_directories(pgax_client PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
