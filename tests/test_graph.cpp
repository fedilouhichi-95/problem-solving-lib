#include <catch2/catch_test_macros.hpp>
#include <limits>
#include <psl/graph/bfs_dfs.hpp>
#include <psl/graph/dijkstra.hpp>
#include <psl/graph/topo_sort.hpp>
#include <psl/utils/constants.hpp>
#include <stdexcept>
#include <vector>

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

TEST_CASE("Dijkstra sentinel, negative weights and overflow guards", "[graph][dijkstra]") {
    std::vector<std::vector<std::pair<int, long long>>> adj(4);
    adj[0] = {{1, 0}, {2, psl::INF}};
    adj[1] = {{2, 5}};
    adj[2] = {};
    adj[3] = {};

    auto dist = psl::dijkstra(adj, 0);
    REQUIRE(dist[0] == 0);
    REQUIRE(dist[1] == 0);
    REQUIRE(dist[2] == 5);
    REQUIRE(dist[3] == psl::INF);

    auto with_negative = adj;
    with_negative[2] = {{3, -1}};
    REQUIRE_THROWS_AS(psl::dijkstra(with_negative, 0), std::invalid_argument);

    auto negative_unreachable = std::vector<std::vector<std::pair<int, long long>>>(2);
    negative_unreachable[0] = {};
    negative_unreachable[1] = {{0, -1}};
    REQUIRE_THROWS_AS(psl::dijkstra(negative_unreachable, 0), std::invalid_argument);

    REQUIRE_THROWS_AS(psl::dijkstra(adj, -1), std::out_of_range);
    REQUIRE_THROWS_AS(psl::dijkstra(adj, 4), std::out_of_range);

    std::vector<std::vector<std::pair<int, long long>>> huge(2);
    huge[0] = {{1, psl::INF - 1}};
    auto huge_dist = psl::dijkstra(huge, 0);
    REQUIRE(huge_dist[1] == psl::INF - 1);
}

TEST_CASE("BFS and DFS input contracts", "[graph]") {
    std::vector<std::vector<int>> disconnected(4);
    disconnected[0] = {1, -1, 99};
    disconnected[1] = {};
    disconnected[2] = {3};
    auto dist = psl::bfs(disconnected, 0);
    REQUIRE(dist == std::vector<int>{0, 1, -1, -1});
    REQUIRE_THROWS_AS(psl::bfs(disconnected, -1), std::out_of_range);
    REQUIRE_THROWS_AS(psl::bfs(disconnected, 4), std::out_of_range);

    std::vector<std::vector<int>> path(3);
    path[0] = {5, -3, 1};
    path[1] = {2};
    REQUIRE(psl::dfs(path, 0) == std::vector<int>{0, 1, 2});
    REQUIRE(psl::dfs(disconnected, 2) == std::vector<int>{2, 3});
    REQUIRE_THROWS_AS(psl::dfs(path, 3), std::out_of_range);

    std::vector<std::vector<int>> empty;
    auto empty_order = psl::topo_sort(empty);
    REQUIRE(empty_order.has_value());
    REQUIRE(empty_order->empty());

    std::vector<std::vector<int>> self_loop(2);
    self_loop[0] = {0};
    REQUIRE_FALSE(psl::topo_sort(self_loop).has_value());

    std::vector<std::vector<int>> with_invalid(3);
    with_invalid[0] = {1, -1, 42};
    with_invalid[1] = {2};
    with_invalid[2] = {-2, 7};
    auto order = psl::topo_sort(with_invalid);
    REQUIRE(order.has_value());
    REQUIRE(order->size() == 3);
    REQUIRE(order->at(0) == 0);
    REQUIRE(order->at(1) == 1);
    REQUIRE(order->at(2) == 2);
}
