#include <catch2/catch_test_macros.hpp>
#include <psl/graph/mst.hpp>
#include <vector>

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
