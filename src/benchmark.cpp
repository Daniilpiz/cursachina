#include "benchmark.hpp"
#include "bfs_sequential.hpp"
#include "bfs_static.hpp"
#include "bfs_dynamic.hpp"
#include "bfs_pool.hpp"

#include <iostream>
#include <iomanip>
#include <chrono>
#include <utility>

void run_benchmark(const Graph& g, int src, int max_threads) {
    using namespace std;
    const std::size_t chunk_size = 1024; 
    using clock = chrono::high_resolution_clock;

    auto t0 = clock::now();
    auto ref = bfs_sequential(g, src);
    auto t1 = clock::now();
    const double t_seq = chrono::duration<double>(t1 - t0).count();

    cout << "\nПоследовательно: " << fixed << setprecision(6) << t_seq << " с\n\n";
    cout << "Потоков | static, с | dyn, с | pool, с | ускорение(pool) | корректно\n";

    for (int p = 1; p <= max_threads; p *= 2) {
        auto run = [&](auto fn) {
            auto s = clock::now();
            auto d = fn(g, src, p);
            auto e = clock::now();
            bool ok = (d == ref);
            return make_pair(chrono::duration<double>(e - s).count(), ok);
        };
        auto a = run(bfs_parallel_static);
        auto b = run([&](const Graph& g_, int s_, int p_) {
        return bfs_parallel_dynamic(g_, s_, p_, chunk_size);
    });
        auto c = run([&](const Graph& g_, int s_, int p_) {   // <-- ОБЕРНУТЬ pool тоже
        return bfs_parallel_pool(g_, s_, p_, chunk_size);
    });
        bool all_ok = a.second && b.second && c.second;

        cout << setw(7)  << p
             << " | " << fixed << setprecision(6) << a.first
             << " | " << b.first
             << " | " << c.first
             << " | x" << (t_seq / c.first)
             << " | " << (all_ok ? "OK" : "ОШИБКА") << "\n";
    }
}