add_library(pgax_exceptions INTERFACE)
add_library(pgax::exceptions ALIAS pgax_exceptions)
target_include_directories(pgax_exceptions INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
