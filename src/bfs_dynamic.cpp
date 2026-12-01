// src/bfs_parallel_dynamic.cpp
#include "bfs_dynamic.hpp"
#include <thread>
#include <atomic>
#include <algorithm>

std::vector<int> bfs_parallel_dynamic(const Graph& g, int src, int num_threads,
                                      std::size_t grain) {
    std::vector<int> dist(g.n, -1);
    std::vector<std::atomic<bool>> visited(g.n);
    for (auto& b : visited) b.store(false, std::memory_order_relaxed);

    dist[src] = 0;
    visited[src].store(true, std::memory_order_relaxed);
    std::vector<int> frontier{src};

    while (!frontier.empty()) {
        const std::size_t n = frontier.size();
        std::atomic<std::size_t> cursor{0};
        std::vector<std::vector<int>> local(num_threads);
        std::vector<std::thread>      threads;
        threads.reserve(num_threads);

        for (int t = 0; t < num_threads; ++t) {
            threads.emplace_back([&, t]() {
                auto& out = local[t];
                for (;;) {
                    std::size_t b = cursor.fetch_add(grain, std::memory_order_relaxed);
                    if (b >= n) break;
                    std::size_t e = std::min(n, b + grain);
                    for (std::size_t i = b; i < e; ++i) {
                        int u  = frontier[i];
                        int nd = dist[u] + 1;
                        for (int v : g.adj[u])
                            if (!visited[v].exchange(true, std::memory_order_relaxed)) {
                                dist[v] = nd;
                                out.push_back(v);
                            }
                    }
                }
            });
        }
        for (auto& th : threads) th.join();

        std::vector<int> next;
        for (auto& b : local) next.insert(next.end(), b.begin(), b.end());
        frontier = std::move(next);
    }
    return dist;
}