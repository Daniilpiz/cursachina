// src/graph_generators.cpp
#include "graph_generators.hpp"
#include <random>

Graph make_grid(int w, int h) {
    Graph g(w * h);
    auto id = [w](int x, int y) { return y * w + x; };
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            if (x + 1 < w) g.addEdge(id(x, y), id(x + 1, y));
            if (y + 1 < h) g.addEdge(id(x, y), id(x, y + 1));
        }
    return g;
}

Graph make_star(int n) {
    Graph g(n);
    for (int i = 1; i < n; ++i) g.addEdge(0, i);
    return g;
}

Graph make_erdos_renyi(int n, double p, unsigned seed) {
    std::mt19937 rng(seed);
    std::bernoulli_distribution d(p);
    Graph g(n);
    for (int u = 0; u < n; ++u)
        for (int v = u + 1; v < n; ++v)
            if (d(rng)) g.addEdge(u, v);
    return g;
}

Graph make_path(int n) {
    Graph g(n);
    for (int i = 0; i + 1 < n; ++i) g.addEdge(i, i + 1);
    return g;
}