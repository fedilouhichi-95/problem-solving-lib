#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <psl/graph/dinic.hpp>
#include <queue>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
long long edmonds_karp(int n, const std::vector<std::tuple<int, int, long long>>& edges, int s,
                       int t) {
    std::vector<std::vector<long long>> capacity(
        static_cast<std::size_t>(n), std::vector<long long>(static_cast<std::size_t>(n), 0));
    for (const auto& [u, v, cap] : edges) {
        if (u != v)
            capacity[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] += cap;
    }
    long long flow = 0;
    while (true) {
        std::vector<int> parent(static_cast<std::size_t>(n), -1);
        std::queue<int> q;
        q.push(s);
        parent[static_cast<std::size_t>(s)] = s;
        while (!q.empty() && parent[static_cast<std::size_t>(t)] == -1) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; ++v) {
                if (parent[static_cast<std::size_t>(v)] == -1 &&
                    capacity[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] > 0) {
                    parent[static_cast<std::size_t>(v)] = u;
                    q.push(v);
                }
            }
        }
        if (parent[static_cast<std::size_t>(t)] == -1)
            break;
        long long add = std::numeric_limits<long long>::max();
        for (int v = t; v != s; v = parent[static_cast<std::size_t>(v)]) {
            int u = parent[static_cast<std::size_t>(v)];
            add = std::min(add, capacity[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)]);
        }
        for (int v = t; v != s; v = parent[static_cast<std::size_t>(v)]) {
            int u = parent[static_cast<std::size_t>(v)];
            capacity[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] -= add;
            capacity[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)] += add;
        }
        flow += add;
    }
    return flow;
}
} // namespace

TEST_CASE("Dinic max-flow and min-cut", "[graph][flow]") {
    psl::Dinic dinic(6);
    const std::vector<std::tuple<int, int, long long>> edges = {
        {0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4},  {1, 3, 12},
        {3, 2, 9},  {2, 4, 14}, {4, 3, 7},  {3, 5, 20}, {4, 5, 4}};
    for (const auto& [u, v, c] : edges)
        dinic.add_edge(u, v, c);
    REQUIRE(dinic.size() == 6);
    REQUIRE(dinic.max_flow(0, 5) == 23);

    auto cut = dinic.min_cut(0);
    REQUIRE(cut[0] == 1);
    REQUIRE(cut[5] == 0);
    long long cut_capacity = 0;
    for (const auto& [u, v, c] : edges) {
        if (cut[static_cast<std::size_t>(u)] && !cut[static_cast<std::size_t>(v)]) {
            cut_capacity += c;
        }
    }
    REQUIRE(cut_capacity == 23);
}

TEST_CASE("Dinic parallel edges, disconnected and validation", "[graph][flow]") {
    psl::Dinic parallel(2);
    parallel.add_edge(0, 1, 3);
    parallel.add_edge(0, 1, 5);
    REQUIRE(parallel.max_flow(0, 1) == 8);

    psl::Dinic disconnected(3);
    disconnected.add_edge(0, 1, 5);
    REQUIRE(disconnected.max_flow(0, 2) == 0);

    psl::Dinic loops(2);
    loops.add_edge(0, 0, 5);
    REQUIRE(loops.max_flow(0, 1) == 0);

    REQUIRE_THROWS_AS(psl::Dinic(-1), std::invalid_argument);
    psl::Dinic small(3);
    REQUIRE_THROWS_AS(small.add_edge(-1, 0, 1), std::out_of_range);
    REQUIRE_THROWS_AS(small.add_edge(0, 3, 1), std::out_of_range);
    REQUIRE_THROWS_AS(small.add_edge(0, 1, -1), std::invalid_argument);
    REQUIRE_THROWS_AS(small.max_flow(0, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(small.max_flow(-1, 2), std::out_of_range);
    REQUIRE_THROWS_AS(small.min_cut(-1), std::out_of_range);
}

TEST_CASE("Dinic matches Edmonds-Karp on random graphs", "[graph][flow][property]") {
    std::mt19937 rng(24680U);
    for (int iter = 0; iter < 40; ++iter) {
        const int n = 2 + (iter % 6);
        const int m = static_cast<int>(rng() % 14);
        std::vector<std::tuple<int, int, long long>> edges;
        psl::Dinic dinic(n);
        for (int e = 0; e < m; ++e) {
            int u = static_cast<int>(rng() % static_cast<unsigned>(n));
            int v = static_cast<int>(rng() % static_cast<unsigned>(n));
            if (u == v)
                continue;
            long long cap = static_cast<long long>(rng() % 11);
            edges.emplace_back(u, v, cap);
            dinic.add_edge(u, v, cap);
        }
        int s = static_cast<int>(rng() % static_cast<unsigned>(n));
        int t = static_cast<int>(rng() % static_cast<unsigned>(n));
        if (s == t)
            t = (t + 1) % n;
        REQUIRE(dinic.max_flow(s, t) == edmonds_karp(n, edges, s, t));
    }
}
