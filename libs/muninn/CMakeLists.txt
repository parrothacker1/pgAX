add_library(muninn STATIC logger.cpp)
add_library(muninn::muninn ALIAS muninn)
target_include_directories(muninn PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
