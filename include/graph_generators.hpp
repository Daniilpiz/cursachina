#pragma once
#include "graph.hpp"

Graph make_grid(int w, int h);
Graph make_star(int n);
Graph make_erdos_renyi(int n, double p, unsigned seed = 42);
Graph make_path(int n);