#pragma once

/**
 * @file dijkstra.hpp
 * @brief Dijkstra's shortest path algorithm for non-negative weighted graphs.
 */

#include <vector>
#include <queue>
#include <utility>
#include <limits>
#include <stdexcept>
#include <cstddef>

namespace psl {

/**
 * @brief Computes shortest path distances from a source vertex using Dijkstra's algorithm.
 * @param adj Adjacency list where adj[u] contains pairs of (neighbor_vertex, edge_weight).
 * @param source Starting vertex index (0-based).
 * @return Vector of minimal distance values from source. Unreachable vertices have value std::numeric_limits<long long>::max().
 * @throws std::out_of_range If source is out of bounds [0, adj.size() - 1].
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

    constexpr long long INF = std::numeric_limits<long long>::max();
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
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }
    }

    return dist;
}

} // namespace psl
