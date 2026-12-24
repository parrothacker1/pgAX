add_library(pgax_network STATIC network.cpp)
target_include_directories(pgax_network PRIVATE ${PROJECT_SOURCE_DIR}/src)
