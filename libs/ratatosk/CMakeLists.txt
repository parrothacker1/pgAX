add_subdirectory(server)
add_subdirectory(client)

add_library(ratatosk STATIC network.cpp)
add_library(ratatosk::ratatosk ALIAS ratatosk)
target_include_directories(ratatosk PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ratatosk PRIVATE ratatosk::server ratatosk::client muninn::muninn)
