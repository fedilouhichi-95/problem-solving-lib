#include <catch2/catch_test_macros.hpp>
#include <psl/graph/lca.hpp>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
int naive_lca(int u, int v, const std::vector<int>& parent, const std::vector<int>& depth) {
    while (depth[u] > depth[v])
        u = parent[u];
    while (depth[v] > depth[u])
        v = parent[v];
    while (u != v) {
        u = parent[u];
        v = parent[v];
    }
    return u;
}
} // namespace

TEST_CASE("LCA basic queries and errors", "[graph][lca]") {
    // 0-1, 0-2, 1-3, 1-4, 2-5, 2-6
    std::vector<std::vector<int>> tree(7);
    auto add = [&](int a, int b) {
        tree[a].push_back(b);
        tree[b].push_back(a);
    };
    add(0, 1);
    add(0, 2);
    add(1, 3);
    add(1, 4);
    add(2, 5);
    add(2, 6);

    psl::LCA lca(tree);
    REQUIRE(lca.depth(0) == 0);
    REQUIRE(lca.depth(3) == 2);
    REQUIRE(lca.query(3, 4) == 1);
    REQUIRE(lca.query(3, 6) == 0);
    REQUIRE(lca.query(5, 6) == 2);
    REQUIRE(lca.query(3, 3) == 3);
    REQUIRE(lca.query(1, 3) == 1);
    REQUIRE(lca.kth_ancestor(3, 1) == 1);
    REQUIRE(lca.kth_ancestor(3, 2) == 0);
    REQUIRE(lca.kth_ancestor(3, 0) == 3);
    REQUIRE(lca.kth_ancestor(3, 3) == -1);
    REQUIRE(lca.distance(3, 6) == 4);
    REQUIRE(lca.distance(3, 4) == 2);

    REQUIRE_THROWS_AS(lca.query(-1, 0), std::out_of_range);
    REQUIRE_THROWS_AS(lca.query(0, 7), std::out_of_range);
    REQUIRE_THROWS_AS(lca.depth(7), std::out_of_range);
    REQUIRE_THROWS_AS(lca.kth_ancestor(0, -1), std::invalid_argument);
    REQUIRE_THROWS_AS(lca.distance(0, 9), std::out_of_range);

    psl::LCA rooted_at_two(tree, 2);
    REQUIRE(rooted_at_two.depth(0) == 1);
    REQUIRE(rooted_at_two.query(3, 6) == 2);
    REQUIRE(rooted_at_two.distance(3, 6) == 4);

    REQUIRE_THROWS_AS(psl::LCA(tree, -1), std::out_of_range);
    REQUIRE_THROWS_AS(psl::LCA(tree, 7), std::out_of_range);
    std::vector<std::vector<int>> empty;
    REQUIRE_THROWS_AS(psl::LCA(empty), std::out_of_range);

    std::vector<std::vector<int>> disconnected(3);
    disconnected[0] = {1};
    disconnected[1] = {0};
    REQUIRE_THROWS_AS(psl::LCA(disconnected), std::invalid_argument);
}

TEST_CASE("LCA random trees match naive parent climbing", "[graph][lca]") {
    std::mt19937 rng(987654U);
    for (int iter = 0; iter < 30; ++iter) {
        const int n = 2 + (iter % 25);
        std::vector<std::vector<int>> tree(static_cast<std::size_t>(n));
        std::vector<int> parent(static_cast<std::size_t>(n), 0);
        std::vector<int> depth(static_cast<std::size_t>(n), 0);
        for (int v = 1; v < n; ++v) {
            int p = static_cast<int>(rng() % static_cast<unsigned>(v));
            parent[static_cast<std::size_t>(v)] = p;
            depth[static_cast<std::size_t>(v)] = depth[static_cast<std::size_t>(p)] + 1;
            tree[static_cast<std::size_t>(v)].push_back(p);
            tree[static_cast<std::size_t>(p)].push_back(v);
        }
        psl::LCA lca(tree, 0);
        for (int q = 0; q < 40; ++q) {
            int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            int expected = naive_lca(u, v, parent, depth);
            REQUIRE(lca.query(u, v) == expected);
            REQUIRE(lca.distance(u, v) == depth[u] + depth[v] - 2 * depth[expected]);
        }
    }
}
