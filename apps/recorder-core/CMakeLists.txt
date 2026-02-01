cmake_minimum_required(VERSION 3.20)

project(recorder-core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(
  recorder-core
  src/main.cpp
  src/core/state.cpp
  src/core/server.cpp
)

target_include_directories(recorder-core PRIVATE src)
target_link_libraries(recorder-core ws2_32)

set_target_properties(recorder-core PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
