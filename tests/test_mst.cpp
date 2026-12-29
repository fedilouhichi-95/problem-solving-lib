#include <catch2/catch_test_macros.hpp>
#include <psl/graph/mst.hpp>
#include <vector>
#include <stdexcept>

TEST_CASE("Kruskal Minimum Spanning Tree", "[graph][mst]") {
    // 4 vertices, edges:
    // (0, 1, 1), (1, 2, 4), (2, 3, 2), (0, 3, 3), (0, 2, 5)
    std::vector<psl::Edge> edges = {
        {0, 1, 1},
        {1, 2, 4},
        {2, 3, 2},
        {0, 3, 3},
        {0, 2, 5}
    };

    auto res = psl::kruskal_mst(4, edges);
    // MST edges should be (0,1,1), (2,3,2), (0,3,3) -> total weight = 1 + 2 + 3 = 6
    REQUIRE(res.is_connected);
    REQUIRE(res.total_weight == 6);
    REQUIRE(res.edges.size() == 3);
}

TEST_CASE("Kruskal edge cases and contracts", "[graph][mst]") {
    auto empty = psl::kruskal_mst(0, {});
    REQUIRE(empty.is_connected);
    REQUIRE(empty.total_weight == 0);
    REQUIRE(empty.edges.empty());
    REQUIRE_THROWS_AS(psl::kruskal_mst(-1, {}), std::invalid_argument);

    auto single = psl::kruskal_mst(1, {{0, 0, 5}, {0, 1, 3}, {-1, 0, 1}, {0, -2, 1}});
    REQUIRE(single.is_connected);
    REQUIRE(single.total_weight == 0);
    REQUIRE(single.edges.empty());

    std::vector<psl::Edge> disconnected = {{0, 1, 2}, {2, 3, 4}, {0, 1, 10}, {1, 0, 1}};
    auto forest = psl::kruskal_mst(4, disconnected);
    REQUIRE_FALSE(forest.is_connected);
    REQUIRE(forest.total_weight == 5);
    REQUIRE(forest.edges.size() == 2);

    std::vector<psl::Edge> invalid = {{0, 9, 1}, {-1, 1, 1}, {1, 2, 5}};
    auto partial = psl::kruskal_mst(3, invalid);
    REQUIRE_FALSE(partial.is_connected);
    REQUIRE(partial.total_weight == 5);
    REQUIRE(partial.edges.size() == 1);

    std::vector<psl::Edge> negative = {{0, 1, -3}, {1, 2, -2}, {0, 2, 10}};
    auto neg_result = psl::kruskal_mst(3, negative);
    REQUIRE(neg_result.is_connected);
    REQUIRE(neg_result.total_weight == -5);
}
