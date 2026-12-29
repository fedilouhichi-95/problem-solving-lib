#include <iostream>
#include <psl/psl.hpp>
#include <vector>

int main() {
    std::vector<std::vector<int>> adj(4);
    adj[0] = {1, 2};
    adj[1] = {2};
    adj[3] = {2};

    auto bfs_dist = psl::bfs(adj, 0);
    std::cout << "BFS distances:";
    for (int d : bfs_dist) {
        std::cout << ' ' << d;
    }
    std::cout << '\n';

    auto order = psl::topo_sort(adj);
    std::cout << "Topological sort:";
    for (int v : *order) {
        std::cout << ' ' << v;
    }
    std::cout << '\n';

    std::vector<psl::Edge> edges = {{0, 1, 1}, {1, 2, 4}, {2, 3, 2}, {0, 3, 3}, {0, 2, 5}};
    auto mst = psl::kruskal_mst(4, edges);
    std::cout << "MST weight: " << mst.total_weight << ", connected: " << mst.is_connected << '\n';
}
