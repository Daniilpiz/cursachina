#include "bfs_static.hpp"
#include <thread>
#include <atomic>
#include <algorithm>

std::vector<int> bfs_parallel_static(const Graph& g, int src, int num_threads) {
    std::vector<int> dist(g.n, -1);
    std::vector<std::atomic<bool>> visited(g.n);
    for (auto& b : visited) b.store(false, std::memory_order_relaxed);

    dist[src] = 0;
    visited[src].store(true, std::memory_order_relaxed);
    std::vector<int> frontier{src};

    while (!frontier.empty()) {
        const std::size_t n     = frontier.size();
        const std::size_t chunk = (n + num_threads - 1) / num_threads;

        std::vector<std::vector<int>> local(num_threads);
        std::vector<std::thread>      threads;
        threads.reserve(num_threads);

        for (int t = 0; t < num_threads; ++t) {
            std::size_t b = t * chunk;
            std::size_t e = std::min(n, b + chunk);
            if (b >= e) break;

            threads.emplace_back([&, t, b, e]() {
                auto& out = local[t];
                out.reserve((e - b) * 2);
                for (std::size_t i = b; i < e; ++i) {
                    int u  = frontier[i];
                    int nd = dist[u] + 1;
                    for (int v : g.adj[u]) {
                        if (!visited[v].exchange(true, std::memory_order_relaxed)) {
                            dist[v] = nd;
                            out.push_back(v);
                        }
                    }
                }
            });
        }
        for (auto& th : threads) th.join();   // барьер уровня

        std::size_t total = 0;
        for (auto& b : local) total += b.size();
        std::vector<int> next;
        next.reserve(total);
        for (auto& b : local) next.insert(next.end(), b.begin(), b.end());
        frontier = std::move(next);
    }
    return dist;
}