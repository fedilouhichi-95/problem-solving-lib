#pragma once

/**
 * @file bellman_ford.hpp
 * @brief Bellman-Ford shortest paths with negative edge and negative cycle detection.
 */

#include <cstddef>
#include <limits>
#include <psl/graph/mst.hpp>
#include <psl/utils/constants.hpp>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @struct BellmanFordResult
 * @brief Result of a Bellman-Ford run from a single source.
 */
struct BellmanFordResult {
    std::vector<long long> dist;    ///< Shortest distances; psl::INF if unreachable.
    std::vector<int> parent;        ///< Predecessor in the shortest-path tree, -1 if none.
    bool has_negative_cycle{false}; ///< True if a negative cycle is reachable from source.
};

namespace detail {

/**
 * @brief Internal saturating addition for shortest-path relaxations.
 * @return False when the result is not strictly below psl::INF (not relaxable).
 */
inline bool bellman_ford_add(long long a, long long b, long long& out) {
#if defined(__SIZEOF_INT128__) && !defined(PSL_NO_INT128)
    __extension__ using i128 = __int128;
    const i128 sum = static_cast<i128>(a) + static_cast<i128>(b);
    if (sum >= static_cast<i128>(psl::INF)) {
        return false;
    }
    if (sum <= -static_cast<i128>(psl::INF)) {
        out = -psl::INF;
        return true;
    }
    out = static_cast<long long>(sum);
    return true;
#else
    if (b > 0 && a > std::numeric_limits<long long>::max() - b) {
        return false;
    }
    if (b < 0 && a < std::numeric_limits<long long>::min() - b) {
        out = -psl::INF;
        return true;
    }
    const long long sum = a + b;
    if (sum >= psl::INF) {
        return false;
    }
    if (sum <= -psl::INF) {
        out = -psl::INF;
        return true;
    }
    out = sum;
    return true;
#endif
}

} // namespace detail

/**
 * @brief Computes shortest paths from source on a directed weighted graph.
 * @param n Number of vertices.
 * @param edges Directed edges u -> v. Edges with endpoints outside [0, n) are ignored.
 * @param source Source vertex.
 * @return Distances, predecessor tree and negative-cycle flag.
 * @throws std::invalid_argument If n < 0.
 * @throws std::out_of_range If source is outside [0, n).
 * @note Finite distances are kept strictly below psl::INF; very negative sums saturate at
 * -psl::INF.
 * @complexity O(n * E)
 */
[[nodiscard]] inline BellmanFordResult bellman_ford(int n, const std::vector<Edge>& edges,
                                                    int source) {
    if (n < 0) {
        throw std::invalid_argument("bellman_ford - Number of vertices must be non-negative");
    }
    if (source < 0 || source >= n) {
        throw std::out_of_range("bellman_ford - Source index out of bounds");
    }

    BellmanFordResult result;
    result.dist.assign(static_cast<std::size_t>(n), psl::INF);
    result.parent.assign(static_cast<std::size_t>(n), -1);
    result.dist[static_cast<std::size_t>(source)] = 0;

    for (int iteration = 0; iteration < n - 1; ++iteration) {
        bool changed = false;
        for (const Edge& edge : edges) {
            if (edge.u < 0 || edge.u >= n || edge.v < 0 || edge.v >= n) {
                continue;
            }
            const long long du = result.dist[static_cast<std::size_t>(edge.u)];
            if (du == psl::INF) {
                continue;
            }
            long long candidate = 0;
            if (!detail::bellman_ford_add(du, edge.weight, candidate)) {
                continue;
            }
            if (candidate < result.dist[static_cast<std::size_t>(edge.v)]) {
                result.dist[static_cast<std::size_t>(edge.v)] = candidate;
                result.parent[static_cast<std::size_t>(edge.v)] = edge.u;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }

    for (const Edge& edge : edges) {
        if (edge.u < 0 || edge.u >= n || edge.v < 0 || edge.v >= n) {
            continue;
        }
        const long long du = result.dist[static_cast<std::size_t>(edge.u)];
        if (du == psl::INF) {
            continue;
        }
        long long candidate = 0;
        if (detail::bellman_ford_add(du, edge.weight, candidate) &&
            candidate < result.dist[static_cast<std::size_t>(edge.v)]) {
            result.has_negative_cycle = true;
            break;
        }
    }

    return result;
}

} // namespace psl
