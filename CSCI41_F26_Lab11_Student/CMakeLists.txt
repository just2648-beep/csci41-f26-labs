cmake_minimum_required(VERSION 3.16)
project(CSCI41_Lab11 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})

if (MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(graph_lib GraphTraversalInt.cpp)
target_include_directories(graph_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(lab11 main_demo.cpp)
target_link_libraries(lab11 PRIVATE graph_lib)

add_executable(lab11_tests tests/public_tests.cpp)
target_link_libraries(lab11_tests PRIVATE graph_lib)
target_include_directories(lab11_tests PRIVATE tests)

enable_testing()
add_test(NAME lab11_public COMMAND lab11_tests)
