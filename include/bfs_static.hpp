// include/bfs_parallel_static.hpp
#pragma once
#include "graph.hpp"
#include <vector>

std::vector<int> bfs_parallel_static(const Graph& g, int src, int num_threads);