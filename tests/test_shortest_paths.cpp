#include <catch2/catch_test_macros.hpp>
#include <limits>
#include <optional>
#include <psl/graph/bellman_ford.hpp>
#include <psl/graph/floyd_warshall.hpp>
#include <psl/utils/constants.hpp>
#include <random>
#include <stdexcept>
#include <vector>

TEST_CASE("Bellman-Ford distances, parents and negative cycle detection", "[graph][bellman_ford]") {
    std::vector<psl::Edge> edges = {{0, 1, 4}, {0, 2, 5}, {1, 2, -3},
                                    {2, 3, 2}, {0, 9, 1}, {-1, 2, 1}};
    auto result = psl::bellman_ford(4, edges, 0);
    REQUIRE_FALSE(result.has_negative_cycle);
    REQUIRE(result.dist == std::vector<long long>{0, 4, 1, 3});
    REQUIRE(result.parent[1] == 0);
    REQUIRE(result.parent[2] == 1);
    REQUIRE(result.parent[3] == 2);

    std::vector<psl::Edge> cycle = {{0, 1, 1}, {1, 2, -3}, {2, 1, 0}};
    auto cyclic = psl::bellman_ford(3, cycle, 0);
    REQUIRE(cyclic.has_negative_cycle);

    std::vector<psl::Edge> unreachable_cycle = {{0, 1, 1}, {2, 3, -1}, {3, 2, -1}};
    auto unreachable = psl::bellman_ford(4, unreachable_cycle, 0);
    REQUIRE_FALSE(unreachable.has_negative_cycle);
    REQUIRE(unreachable.dist == std::vector<long long>{0, 1, psl::INF, psl::INF});

    std::vector<psl::Edge> huge = {{0, 1, psl::INF - 1},
                                   {0, 2, std::numeric_limits<long long>::max()}};
    auto huge_result = psl::bellman_ford(3, huge, 0);
    REQUIRE(huge_result.dist[1] == psl::INF - 1);
    REQUIRE(huge_result.dist[2] == psl::INF);

    REQUIRE_THROWS_AS(psl::bellman_ford(-1, {}, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::bellman_ford(3, edges, -1), std::out_of_range);
    REQUIRE_THROWS_AS(psl::bellman_ford(3, edges, 3), std::out_of_range);

    auto empty_edges = psl::bellman_ford(3, {}, 1);
    REQUIRE(empty_edges.dist == std::vector<long long>{psl::INF, 0, psl::INF});
    REQUIRE_FALSE(empty_edges.has_negative_cycle);
}

TEST_CASE("Floyd-Warshall distances, paths and negative cycle detection",
          "[graph][floyd_warshall]") {
    const long long INF = psl::INF;
    std::vector<std::vector<long long>> w = {
        {0, 3, 8, INF}, {INF, 0, 2, 7}, {INF, INF, 0, 1}, {INF, INF, INF, 0}};
    auto fw = psl::floyd_warshall(w);
    REQUIRE_FALSE(fw.has_negative_cycle());
    REQUIRE(fw.dist[0][3] == 6);
    REQUIRE(fw.dist[0][2] == 5);
    REQUIRE(fw.dist[3][0] == INF);
    REQUIRE(fw.path(0, 3) == std::optional<std::vector<int>>{{0, 1, 2, 3}});
    REQUIRE(fw.path(0, 0) == std::optional<std::vector<int>>{{0}});
    REQUIRE_FALSE(fw.path(3, 0).has_value());
    REQUIRE_THROWS_AS(fw.path(-1, 0), std::out_of_range);
    REQUIRE_THROWS_AS(fw.path(0, 4), std::out_of_range);

    std::vector<std::vector<long long>> neg_edge = {{0, 4, 5}, {INF, 0, -2}, {INF, INF, 0}};
    auto neg = psl::floyd_warshall(neg_edge);
    REQUIRE_FALSE(neg.has_negative_cycle());
    REQUIRE(neg.dist[0][2] == 2);
    REQUIRE(neg.path(0, 2) == std::optional<std::vector<int>>{{0, 1, 2}});

    std::vector<std::vector<long long>> neg_cycle = {{0, 1}, {-2, 0}};
    auto cyclic = psl::floyd_warshall(neg_cycle);
    REQUIRE(cyclic.has_negative_cycle());
    REQUIRE_FALSE(cyclic.path(0, 1).has_value());

    auto empty = psl::floyd_warshall(std::vector<std::vector<long long>>{});
    REQUIRE(empty.dist.empty());
    REQUIRE_FALSE(empty.has_negative_cycle());
    REQUIRE_THROWS_AS(empty.path(0, 0), std::out_of_range);

    std::vector<std::vector<long long>> non_square = {{0, 1}, {1}};
    REQUIRE_THROWS_AS(psl::floyd_warshall(non_square), std::invalid_argument);
}

TEST_CASE("Bellman-Ford and Floyd-Warshall agree on DAGs", "[graph][shortest_paths][property]") {
    std::mt19937 rng(13579U);
    for (int iter = 0; iter < 60; ++iter) {
        const int n = 1 + (iter % 7);
        std::vector<psl::Edge> edges;
        std::vector<std::vector<long long>> matrix(
            static_cast<std::size_t>(n),
            std::vector<long long>(static_cast<std::size_t>(n), psl::INF));
        for (int i = 0; i < n; ++i)
            matrix[static_cast<std::size_t>(i)][static_cast<std::size_t>(i)] = 0;
        for (int u = 0; u < n; ++u) {
            for (int v = u + 1; v < n; ++v) {
                if (rng() % 3 == 0)
                    continue;
                long long weight = static_cast<long long>(rng() % 15) - 5;
                edges.push_back({u, v, weight});
                matrix[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] = weight;
            }
        }
        auto fw = psl::floyd_warshall(matrix);
        auto bf = psl::bellman_ford(n, edges, 0);
        REQUIRE_FALSE(fw.has_negative_cycle());
        REQUIRE_FALSE(bf.has_negative_cycle);
        for (int v = 0; v < n; ++v) {
            REQUIRE(bf.dist[static_cast<std::size_t>(v)] ==
                    fw.dist[0][static_cast<std::size_t>(v)]);
        }
    }
}
