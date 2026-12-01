#include <iostream>
#include <string>
#include <thread>
#include <limits>
#include <algorithm>

#include "graph.hpp"
#include "graph_generators.hpp"
#include "benchmark.hpp"
#include "bfs_sequential.hpp"
#include "bfs_pool.hpp"
using namespace std;

static int ask_int(const string& p, int def) {
    cout << p << " [" << def << "]: ";
    string s; getline(cin, s);
    if (s.empty()) return def;
    try { return stoi(s); } catch (...) { return def; }
}
static double ask_double(const string& p, double def) {
    cout << p << " [" << def << "]: ";
    string s; getline(cin, s);
    if (s.empty()) return def;
    try { return stod(s); } catch (...) { return def; }
}

static Graph build_graph_from_menu() {
    cout << "\nТип графа:\n"
         << "  1) Grid (w x h)\n"
         << "  2) Star (n)\n"
         << "  3) Erdos-Renyi (n, p)\n"
         << "  4) Path (n)\n"
         << "  5) Ручной ввод\n"
         << "> ";
    int choice = 1;
    if (!(cin >> choice)) { choice = 1; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {
        case 1: return make_grid(ask_int("Ширина", 100),
                                 ask_int("Высота", 100));
        case 2: return make_star(ask_int("Вершин", 100000));
        case 3: return make_erdos_renyi(ask_int("Вершин", 3000),
                                        ask_double("Вероятность ребра", 0.01));
        case 4: return make_path(ask_int("Вершин", 100000));
        case 5: {
            int n = ask_int("Вершин", 6);
            Graph g(n);
            int m = ask_int("Рёбер", 5);
            cout << "Введите " << m << " пар (u v), нумерация с 0:\n";
            for (int i = 0; i < m; ++i) {
                int u, v;
                if (!(cin >> u >> v)) { cin.clear(); break; }
                if (u >= 0 && u < n && v >= 0 && v < n) g.addEdge(u, v);
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return g;
        }
        default:
            cout << "Неизвестный выбор, использую Grid 50x50\n";
            return make_grid(50, 50);
    }
}

int main() {
    cout << "=== Параллельный BFS ===\n";
    int max_threads = static_cast<int>(thread::hardware_concurrency());
    if (max_threads <= 0) max_threads = 4;
    cout << "Доступно потоков: " << max_threads << "\n";

    for (;;) {
        cout << "\n1) Бенчмарк (static vs dynamic vs pool)\n"
             << "2) Одиночный прогон (seq vs pool) + метрики\n"
             << "0) Выход\n> ";
        int mode = 0;
        if (!(cin >> mode)) break;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (mode == 0) break;

        Graph g = build_graph_from_menu();
        size_t edges = 0;
        for (auto& a : g.adj) edges += a.size();
        edges /= 2;
        cout << "Граф: " << g.n << " вершин, " << edges << " рёбер\n";

        int src = ask_int("Источник (src)", 0);
        if (src < 0 || src >= g.n) { cout << "Некорректный источник\n"; continue; }

        if (mode == 1) {
            run_benchmark(g, src, max_threads);
        } else {
            auto ref = bfs_sequential(g, src);
            auto par = bfs_parallel_pool(g, src, max_threads);
            cout << "Совпадают: " << (ref == par ? "да" : "НЕТ") << "\n";
            int reach = 0, maxd = 0;
            for (int d : ref)
                if (d >= 0) { ++reach; maxd = max(maxd, d); }
            cout << "Достижимо: " << reach << "/" << g.n
                 << ", максимальное расстояние: " << maxd << "\n";
        }
    }
    cout << "Выход.\n";
    return 0;
}