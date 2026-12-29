#include <psl/psl.hpp>
#include <iostream>

int main() {
    psl::fast_io();

    psl::dsu dsu(5);
    dsu.unite(0, 1);
    dsu.unite(1, 2);
    std::cout << "0 and 2 connected: " << dsu.connected(0, 2) << '\n';

    std::vector<std::vector<std::pair<int, long long>>> adj(3);
    adj[0] = {{1, 4}, {2, 1}};
    adj[2] = {{1, 1}};
    auto dist = psl::dijkstra(adj, 0);
    std::cout << "Distance 0 -> 1: " << dist[1] << '\n';
}
