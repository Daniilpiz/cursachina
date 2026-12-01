cmake_minimum_required(VERSION 3.16)
project(bfs_parallel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Threads REQUIRED)

add_executable(bfs_parallel
    src/main.cpp
    src/graph.cpp
    src/graph_generators.cpp
    src/bfs_sequential.cpp
    src/bfs_static.cpp
    src/bfs_dynamic.cpp
    src/bfs_pool.cpp
    src/benchmark.cpp
)

target_include_directories(bfs_parallel PRIVATE include)
target_link_libraries(bfs_parallel PRIVATE Threads::Threads)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bfs_parallel PRIVATE -Wall -Wextra -O2)
endif()