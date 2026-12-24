add_library(pgax_planner STATIC planner.cpp)
target_include_directories(pgax_planner PUBLIC ${PROJECT_SOURCE_DIR}/src)
