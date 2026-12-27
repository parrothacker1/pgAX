add_library(pgax_logger STATIC logger.cpp)
add_library(pgax::utils::logger ALIAS pgax_logger)
target_include_directories(pgax_logger PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(pgax_logger PUBLIC pgax::exceptions)
