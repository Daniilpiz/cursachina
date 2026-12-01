#pragma once
#include <vector>

struct Graph {
    int n = 0;
    std::vector<std::vector<int>> adj;

    explicit Graph(int n_ = 0);
    void addEdge(int u, int v);   // неориентированное ребро
};