#include "graph.hpp"

Graph::Graph(int n_) : n(n_), adj(n_) {}

void Graph::addEdge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}