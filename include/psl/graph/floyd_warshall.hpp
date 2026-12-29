#pragma once

/**
 * @file floyd_warshall.hpp
 * @brief All-pairs shortest paths with Floyd-Warshall and path reconstruction.
 */

#include <cstddef>
#include <limits>
#include <optional>
#include <psl/utils/constants.hpp>
#include <stdexcept>
#include <vector>

namespace psl {

namespace detail {

inline bool floyd_warshall_add(long long a, long long b, long long& out) {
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
 * @struct FloydWarshallResult
 * @brief Result of an all-pairs shortest-path computation.
 */
struct FloydWarshallResult {
    std::vector<std::vector<long long>> dist; ///< Distance matrix; psl::INF if unreachable.
    std::vector<std::vector<int>> next;       ///< Next-hop matrix used for path reconstruction.

    /**
     * @brief Reconstructs one shortest path from from to to.
     * @return The vertex sequence, or std::nullopt if unreachable or if any negative cycle exists.
     * @throws std::out_of_range If from or to is outside [0, n).
     * @complexity O(path length)
     */
    [[nodiscard]] std::optional<std::vector<int>> path(int from, int to) const {
        const int n = static_cast<int>(dist.size());
        if (from < 0 || from >= n || to < 0 || to >= n) {
            throw std::out_of_range("FloydWarshallResult::path - Vertex index out of bounds");
        }
        if (has_negative_cycle() ||
            dist[static_cast<std::size_t>(from)][static_cast<std::size_t>(to)] == psl::INF) {
            return std::nullopt;
        }
        if (from == to) {
            return std::vector<int>{from};
        }
        std::vector<int> result;
        result.reserve(static_cast<std::size_t>(n));
        int current = from;
        result.push_back(current);
        while (current != to) {
            const int nxt = next[static_cast<std::size_t>(current)][static_cast<std::size_t>(to)];
            if (nxt < 0 || nxt >= n) {
                return std::nullopt;
            }
            current = nxt;
            result.push_back(current);
            if (result.size() > static_cast<std::size_t>(n) + 1) {
                return std::nullopt;
            }
        }
        return result;
    }

    /**
     * @brief Returns true if the graph contains a negative cycle.
     * @complexity O(n)
     */
    [[nodiscard]] bool has_negative_cycle() const {
        for (std::size_t i = 0; i < dist.size(); ++i) {
            if (dist[i][i] < 0) {
                return true;
            }
        }
        return false;
    }
};

/**
 * @brief Computes all-pairs shortest paths using Floyd-Warshall.
 * @param weight Square adjacency matrix. psl::INF (or any value >= psl::INF) means no edge.
 *               The diagonal is initialized to min(0, weight[i][i]) so negative self-loops are
 * detected.
 * @return Distance and next-hop matrices plus path helpers.
 * @throws std::invalid_argument If weight is not a square matrix.
 * @complexity O(n^3) time, O(n^2) memory.
 */
[[nodiscard]] inline FloydWarshallResult
floyd_warshall(const std::vector<std::vector<long long>>& weight) {
    const std::size_t n = weight.size();
    for (const auto& row : weight) {
        if (row.size() != n) {
            throw std::invalid_argument("floyd_warshall - Weight matrix must be square");
        }
    }

    FloydWarshallResult result;
    result.dist.assign(n, std::vector<long long>(n, psl::INF));
    result.next.assign(n, std::vector<int>(n, -1));

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            long long value = weight[i][j];
            if (value >= psl::INF) {
                value = psl::INF;
            }
            if (i == j) {
                value = std::min(0LL, value);
            }
            result.dist[i][j] = value;
            if (i == j) {
                result.next[i][j] = static_cast<int>(j);
            } else if (value < psl::INF) {
                result.next[i][j] = static_cast<int>(j);
            }
        }
    }

    for (std::size_t k = 0; k < n; ++k) {
        for (std::size_t i = 0; i < n; ++i) {
            if (result.dist[i][k] == psl::INF) {
                continue;
            }
            for (std::size_t j = 0; j < n; ++j) {
                if (result.dist[k][j] == psl::INF) {
                    continue;
                }
                long long candidate = 0;
                if (!detail::floyd_warshall_add(result.dist[i][k], result.dist[k][j], candidate)) {
                    continue;
                }
                if (candidate < result.dist[i][j]) {
                    result.dist[i][j] = candidate;
                    result.next[i][j] = result.next[i][k];
                }
            }
        }
    }

    return result;
}

} // namespace psl
