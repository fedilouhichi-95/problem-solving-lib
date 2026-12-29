#pragma once

/**
 * @file mst.hpp
 * @brief Minimum Spanning Tree (MST) algorithms using Kruskal's algorithm and UnionFind.
 */

#include <algorithm>
#include <cstddef>
#include <psl/data_structures/union_find.hpp>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @struct Edge
 * @brief Weighted graph edge connecting vertex u and vertex v.
 */
struct Edge {
    int u;
    int v;
    long long weight;

    /**
     * @brief Less-than operator for sorting edges by weight ascending.
     */
    bool operator<(const Edge& other) const { return weight < other.weight; }
};

/**
 * @struct MSTResult
 * @brief Container for Minimum Spanning Tree computation output.
 */
struct MSTResult {
    long long total_weight{0}; ///< Sum of weights of selected edges.
    std::vector<Edge> edges;   ///< Edges selected for the minimum spanning forest.
    bool is_connected{
        false}; ///< True if all vertices are in one component (always true for n == 0).
};

/**
 * @brief Computes the Minimum Spanning Tree (MST) using Kruskal's algorithm.
 * @param n Number of vertices (0 to n - 1).
 * @param edges Vector of undirected graph edges. Edges with endpoints outside [0, n) are ignored.
 * @return MSTResult containing total weight, selected MST edges, and connectivity status.
 *         For n == 0, the result is {0, {}, true}.
 * @throws std::invalid_argument If n < 0.
 * @note Negative edge weights are allowed. Self-loops are ignored.
 * @complexity O(E log E)
 */
[[nodiscard]] inline MSTResult kruskal_mst(int n, std::vector<Edge> edges) {
    if (n < 0) {
        throw std::invalid_argument("kruskal_mst - Number of vertices must be non-negative");
    }
    if (n == 0) {
        return {0, {}, true};
    }

    std::sort(edges.begin(), edges.end());
    UnionFind uf(static_cast<std::size_t>(n));

    MSTResult result;
    result.edges.reserve(static_cast<std::size_t>(n - 1));

    for (const auto& edge : edges) {
        if (edge.u >= 0 && edge.u < n && edge.v >= 0 && edge.v < n) {
            if (uf.unite(edge.u, edge.v)) {
                result.total_weight += edge.weight;
                result.edges.push_back(edge);
                if (result.edges.size() == static_cast<std::size_t>(n - 1)) {
                    break;
                }
            }
        }
    }

    result.is_connected = (n == 1) || (result.edges.size() == static_cast<std::size_t>(n - 1));
    return result;
}

} // namespace psl
