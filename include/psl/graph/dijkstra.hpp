#pragma once

/**
 * @file dijkstra.hpp
 * @brief Dijkstra's shortest path algorithm for non-negative weighted graphs.
 */

#include <psl/utils/constants.hpp>
#include <vector>
#include <queue>
#include <utility>
#include <functional>
#include <stdexcept>
#include <cstddef>

namespace psl {

/**
 * @brief Computes shortest path distances from a source vertex using Dijkstra's algorithm.
 * @param adj Adjacency list where adj[u] contains pairs of (neighbor_vertex, edge_weight).
 * @param source Starting vertex index (0-based).
 * @return Vector of minimal distance values from source. Unreachable vertices have value psl::INF.
 * @throws std::out_of_range If source is out of bounds [0, adj.size() - 1].
 * @throws std::invalid_argument If any edge has a negative weight.
 * @note Finite distances are strictly less than psl::INF; neighbors outside [0, V) are ignored.
 * @complexity O((V + E) log V)
 */
[[nodiscard]] inline std::vector<long long> dijkstra(
    const std::vector<std::vector<std::pair<int, long long>>>& adj,
    int source
) {
    std::size_t n = adj.size();
    if (source < 0 || static_cast<std::size_t>(source) >= n) {
        throw std::out_of_range("dijkstra - Source index out of bounds");
    }

    for (const auto& edges : adj) {
        for (const auto& [neighbor, weight] : edges) {
            (void)neighbor;
            if (weight < 0) {
                throw std::invalid_argument("dijkstra - Negative edge weight");
            }
        }
    }

    constexpr long long INF = psl::INF;
    std::vector<long long> dist(n, INF);

    using Element = std::pair<long long, int>; // (distance, vertex)
    std::priority_queue<Element, std::vector<Element>, std::greater<Element>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) {
            continue;
        }

        for (const auto& [v, weight] : adj[u]) {
            if (v >= 0 && static_cast<std::size_t>(v) < n) {
                if (weight >= INF - d) {
                    continue;
                }
                const long long nd = d + weight;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push({nd, v});
                }
            }
        }
    }

    return dist;
}

} // namespace psl
