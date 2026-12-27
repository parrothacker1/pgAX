cmake_minimum_required(VERSION 4.0.0)
project(muninn LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_CXX_STANDARD 23)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()
include(CTest)

add_library(muninn STATIC logger.cpp)
add_library(muninn::muninn ALIAS muninn)
target_include_directories(muninn PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(BUILD_TESTING)
  include(${CMAKE_CURRENT_SOURCE_DIR}/../tests.cmake)
  add_library_tests(muninn)
endif()
