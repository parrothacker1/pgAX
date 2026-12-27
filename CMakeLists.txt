cmake_minimum_required(VERSION 4.0.0)
project(pgAX
  VERSION 0.0.1
  LANGUAGES CXX
)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wpadded)

add_subdirectory(libs/muninn)
add_subdirectory(libs/ratatosk)
add_subdirectory(src/parser)
add_subdirectory(src/planner)

# pgAX only ever uses these names, never the library codenames
add_library(pgax::logger ALIAS muninn)
add_library(pgax::network ALIAS ratatosk)

add_executable(pgAX src/main.cpp)

target_include_directories(pgAX PRIVATE src/include)
target_link_libraries(pgAX PRIVATE pgax::logger)
target_link_libraries(pgAX PRIVATE pgax::network)
target_link_libraries(pgAX PRIVATE pgax_planner)
target_link_libraries(pgAX PRIVATE pgax_parser)
