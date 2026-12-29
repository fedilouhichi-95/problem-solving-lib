#pragma once

/**
 * @file topo_sort.hpp
 * @brief Topological Sort for Directed Acyclic Graphs (DAG) using Kahn's algorithm (BFS).
 */

#include <cstddef>
#include <optional>
#include <queue>
#include <vector>

namespace psl {

/**
 * @brief Computes a topological sorting of a Directed Acyclic Graph (DAG) using Kahn's algorithm.
 * @param adj Adjacency list where adj[u] contains the outgoing neighbors of vertex u.
 * @return std::optional<std::vector<int>> with vertex ordering, or std::nullopt if a cycle is
 * detected.
 * @note Neighbors outside [0, V) are ignored.
 * @complexity O(V + E)
 */
[[nodiscard]] inline std::optional<std::vector<int>>
topo_sort(const std::vector<std::vector<int>>& adj) {
    std::size_t n = adj.size();
    std::vector<int> in_degree(n, 0);

    for (std::size_t u = 0; u < n; ++u) {
        for (int v : adj[u]) {
            if (v >= 0 && static_cast<std::size_t>(v) < n) {
                in_degree[v]++;
            }
        }
    }

    std::queue<int> q;
    for (std::size_t i = 0; i < n; ++i) {
        if (in_degree[i] == 0) {
            q.push(static_cast<int>(i));
        }
    }

    std::vector<int> order;
    order.reserve(n);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);

        for (int v : adj[u]) {
            if (v >= 0 && static_cast<std::size_t>(v) < n) {
                if (--in_degree[v] == 0) {
                    q.push(v);
                }
            }
        }
    }

    if (order.size() != n) {
        return std::nullopt;
    }

    return order;
}

} // namespace psl
