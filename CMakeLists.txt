cmake_minimum_required(VERSION 4.0.0)
project(pgAX
  VERSION 0.0.1
  LANGUAGES CXX
)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wpadded)

add_subdirectory(src/exceptions)
add_subdirectory(src/network)
add_subdirectory(src/parser)
add_subdirectory(src/planner)
add_subdirectory(src/utils)

add_executable(pgAX src/main.cpp)

target_link_libraries(pgAX PRIVATE pgax_network)
target_link_libraries(pgAX PRIVATE pgax_planner)
target_link_libraries(pgAX PRIVATE pgax_parser)
