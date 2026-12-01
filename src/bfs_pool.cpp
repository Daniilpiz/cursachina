#include "bfs_pool.hpp"
#include "simple_barrier.hpp"
#include <thread>
#include <atomic>
#include <algorithm>

std::vector<int> bfs_parallel_pool(const Graph& g, int src, int num_threads,
                                   std::size_t grain) {
    std::vector<int> dist(g.n, -1);
    std::vector<std::atomic<bool>> visited(g.n);
    for (auto& b : visited) b.store(false, std::memory_order_relaxed);
    dist[src] = 0;
    visited[src].store(true, std::memory_order_relaxed);

    std::vector<int> frontier{src};
    std::vector<int> next;
    SimpleBarrier sync(num_threads);
    std::vector<std::vector<int>> local(num_threads);

    std::vector<std::thread> pool;
    pool.reserve(num_threads);

    for (int t = 0; t < num_threads; ++t) {
        pool.emplace_back([&, t]() {
            auto& out = local[t];
            for (;;) {
                const std::size_t n = frontier.size();
                std::atomic<std::size_t> cursor{0};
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
                sync.wait();                               // конец уровня

                if (t == 0) {                              // один поток сливает буферы
                    next.clear();
                    for (auto& b : local) {
                        next.insert(next.end(), b.begin(), b.end());
                        b.clear();
                    }
                    frontier.swap(next);
                }
                sync.wait();                               // новые данные видимы

                if (frontier.empty()) break;
            }
        });
    }
    for (auto& th : pool) th.join();
    return dist;
}