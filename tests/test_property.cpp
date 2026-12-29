#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <functional>
#include <limits>
#include <psl/data_structures/fenwick_tree.hpp>
#include <psl/data_structures/segment_tree.hpp>
#include <psl/data_structures/sparse_table.hpp>
#include <psl/graph/dijkstra.hpp>
#include <psl/string/kmp.hpp>
#include <psl/utils/constants.hpp>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

long long brute_reference_dijkstra(const std::vector<std::vector<std::pair<int, long long>>>& adj,
                                   int source) {
    const int n = static_cast<int>(adj.size());
    std::vector<long long> dist(static_cast<std::size_t>(n), psl::INF);
    std::vector<bool> used(static_cast<std::size_t>(n), false);
    dist[static_cast<std::size_t>(source)] = 0;
    for (int it = 0; it < n; ++it) {
        int u = -1;
        for (int i = 0; i < n; ++i) {
            if (!used[static_cast<std::size_t>(i)] &&
                (u == -1 ||
                 dist[static_cast<std::size_t>(i)] < dist[static_cast<std::size_t>(u)])) {
                u = i;
            }
        }
        if (u == -1 || dist[static_cast<std::size_t>(u)] == psl::INF) {
            break;
        }
        used[static_cast<std::size_t>(u)] = true;
        for (const auto& [v, w] : adj[static_cast<std::size_t>(u)]) {
            if (dist[static_cast<std::size_t>(u)] + w < dist[static_cast<std::size_t>(v)]) {
                dist[static_cast<std::size_t>(v)] = dist[static_cast<std::size_t>(u)] + w;
            }
        }
    }
    return dist[static_cast<std::size_t>(source)];
}

std::vector<int> brute_kmp(const std::string& text, const std::string& pattern) {
    std::vector<int> result;
    if (pattern.empty() || pattern.size() > text.size()) {
        return result;
    }
    for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
        if (text.compare(i, pattern.size(), pattern) == 0) {
            result.push_back(static_cast<int>(i));
        }
    }
    return result;
}

} // namespace

TEST_CASE("Property tests for data structures", "[property]") {
    std::mt19937 rng(20261229U);
    std::uniform_int_distribution<int> value_dist(-20, 20);
    std::uniform_int_distribution<int> index_dist(0, 39);

    for (int iter = 0; iter < 200; ++iter) {
        const int n = iter % 41;
        std::vector<long long> values(static_cast<std::size_t>(n));
        for (auto& v : values) {
            v = value_dist(rng);
        }
        psl::FenwickTree bit(values);
        for (int i = 0; i < n; ++i) {
            long long expected = 0;
            for (int j = 0; j <= i; ++j)
                expected += values[static_cast<std::size_t>(j)];
            REQUIRE(bit.prefix_sum(i) == expected);
            for (int l = 0; l <= i; ++l) {
                long long range = 0;
                for (int j = l; j <= i; ++j)
                    range += values[static_cast<std::size_t>(j)];
                REQUIRE(bit.range_sum(l, i + 1) == range);
            }
        }
        if (n > 0) {
            int idx = index_dist(rng) % n;
            long long delta = value_dist(rng);
            values[static_cast<std::size_t>(idx)] += delta;
            bit.update(idx, delta);
            REQUIRE(bit.prefix_sum(n - 1) == std::accumulate(values.begin(), values.end(), 0LL));
        }

        psl::SegmentTree<long long> sum_tree(values, 0);
        for (int l = 0; l <= n; ++l) {
            for (int r = l; r <= n; ++r) {
                long long expected = 0;
                for (int i = l; i < r; ++i)
                    expected += values[static_cast<std::size_t>(i)];
                REQUIRE(sum_tree.query(l, r) == expected);
            }
        }
        if (n > 0) {
            int idx = index_dist(rng) % n;
            long long nv = value_dist(rng);
            values[static_cast<std::size_t>(idx)] = nv;
            sum_tree.update(idx, nv);
            REQUIRE(sum_tree.query(0, n) == std::accumulate(values.begin(), values.end(), 0LL));
        }

        if (n > 0) {
            psl::SparseTable<long long> min_table(values);
            for (int l = 0; l < n; ++l) {
                long long expected = values[static_cast<std::size_t>(l)];
                for (int r = l + 1; r <= n; ++r) {
                    expected = std::min(expected, values[static_cast<std::size_t>(r - 1)]);
                    REQUIRE(min_table.query(l, r) == expected);
                }
            }
        }
    }
}

TEST_CASE("Property tests for Dijkstra and KMP", "[property]") {
    std::mt19937 rng(424242U);
    std::uniform_int_distribution<int> node_dist(0, 7);
    std::uniform_int_distribution<int> weight_dist(0, 9);
    std::uniform_int_distribution<int> edge_count_dist(0, 20);

    for (int iter = 0; iter < 200; ++iter) {
        const int n = 1 + (iter % 8);
        std::vector<std::vector<std::pair<int, long long>>> adj(static_cast<std::size_t>(n));
        const int edge_count = edge_count_dist(rng);
        for (int e = 0; e < edge_count; ++e) {
            int u = node_dist(rng) % n;
            int v = node_dist(rng) % n;
            long long w = weight_dist(rng);
            adj[static_cast<std::size_t>(u)].push_back({v, w});
        }
        const int source = (iter * 3) % n;
        std::vector<long long> expected(static_cast<std::size_t>(n), psl::INF);
        expected[static_cast<std::size_t>(source)] = 0;
        std::vector<bool> used(static_cast<std::size_t>(n), false);
        for (int it = 0; it < n; ++it) {
            int u = -1;
            for (int i = 0; i < n; ++i) {
                if (!used[static_cast<std::size_t>(i)] &&
                    (u == -1 || expected[static_cast<std::size_t>(i)] <
                                    expected[static_cast<std::size_t>(u)])) {
                    u = i;
                }
            }
            if (u == -1 || expected[static_cast<std::size_t>(u)] == psl::INF)
                break;
            used[static_cast<std::size_t>(u)] = true;
            for (const auto& [v, w] : adj[static_cast<std::size_t>(u)]) {
                if (expected[static_cast<std::size_t>(u)] + w <
                    expected[static_cast<std::size_t>(v)]) {
                    expected[static_cast<std::size_t>(v)] =
                        expected[static_cast<std::size_t>(u)] + w;
                }
            }
        }
        auto actual = psl::dijkstra(adj, source);
        REQUIRE(actual == expected);
        (void)brute_reference_dijkstra;
    }

    std::uniform_int_distribution<int> char_dist(0, 1);
    for (int iter = 0; iter < 200; ++iter) {
        const int n = iter % 30;
        const int m = (iter * 7) % 6;
        std::string text;
        std::string pattern;
        for (int i = 0; i < n; ++i)
            text.push_back(static_cast<char>('a' + char_dist(rng)));
        for (int i = 0; i < m; ++i)
            pattern.push_back(static_cast<char>('a' + char_dist(rng)));
        REQUIRE(psl::kmp_search(text, pattern) == brute_kmp(text, pattern));
    }
}
