#include <catch2/catch_test_macros.hpp>
#include <psl/graph/bfs_dfs.hpp>
#include <psl/graph/dijkstra.hpp>
#include <psl/graph/topo_sort.hpp>
#include <vector>
#include <limits>

TEST_CASE("BFS and DFS traversal", "[graph]") {
    // 0 -> 1 -> 2
    // |         ^
    // v         |
    // 3 --------+
    std::vector<std::vector<int>> adj(4);
    adj[0] = {1, 3};
    adj[1] = {2};
    adj[2] = {};
    adj[3] = {2};

    auto bfs_dist = psl::bfs(adj, 0);
    REQUIRE(bfs_dist == std::vector<int>{0, 1, 2, 1});

    auto dfs_order = psl::dfs(adj, 0);
    REQUIRE(dfs_order.size() == 4);
    REQUIRE(dfs_order[0] == 0);
}

TEST_CASE("Dijkstra shortest path", "[graph]") {
    // Graph:
    // (0) --4--> (1) --2--> (2)
    //  |          ^         ^
    //  +----1--->(3)--5-----+
    std::vector<std::vector<std::pair<int, long long>>> adj(4);
    adj[0] = {{1, 4}, {3, 1}};
    adj[1] = {{2, 2}};
    adj[2] = {};
    adj[3] = {{1, 2}, {2, 5}};

    auto dist = psl::dijkstra(adj, 0);

    REQUIRE(dist[0] == 0);
    REQUIRE(dist[1] == 3);
    REQUIRE(dist[2] == 5);
    REQUIRE(dist[3] == 1);
}

TEST_CASE("Topological Sort", "[graph]") {
    std::vector<std::vector<int>> dag(4);
    dag[0] = {1, 2};
    dag[1] = {3};
    dag[2] = {3};
    dag[3] = {};

    auto order = psl::topo_sort(dag);
    REQUIRE(order.has_value());
    REQUIRE(order->size() == 4);

    std::vector<std::vector<int>> cyclic(3);
    cyclic[0] = {1};
    cyclic[1] = {2};
    cyclic[2] = {0};

    auto cyclic_order = psl::topo_sort(cyclic);
    REQUIRE_FALSE(cyclic_order.has_value());
}
