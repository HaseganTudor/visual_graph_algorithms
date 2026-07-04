cmake_minimum_required(VERSION 3.16)
project(main)

add_executable(main 
  src/main.cpp
  src/Graph.cpp
)

target_link_libraries(main raylib)
