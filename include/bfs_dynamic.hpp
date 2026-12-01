#pragma once
#include "graph.hpp"
#include <vector>
#include <cstddef>

std::vector<int> bfs_parallel_dynamic(const Graph& g, int src, int num_threads,
                                      std::size_t grain = 64);