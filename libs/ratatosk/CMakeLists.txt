cmake_minimum_required(VERSION 4.0.0)
project(ratatosk LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_CXX_STANDARD 23)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()
include(CTest)

if(NOT TARGET muninn::muninn)
  add_subdirectory(../muninn muninn)
endif()

add_subdirectory(server)
add_subdirectory(client)

add_library(ratatosk STATIC network.cpp)
add_library(ratatosk::ratatosk ALIAS ratatosk)
target_include_directories(ratatosk PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(ratatosk PRIVATE ratatosk::server ratatosk::client muninn::muninn)

if(BUILD_TESTING)
  include(${CMAKE_CURRENT_SOURCE_DIR}/../tests.cmake)
  add_library_tests(ratatosk)
endif()
