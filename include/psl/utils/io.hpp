#pragma once

/**
 * @file io.hpp
 * @brief Fast I/O helpers and stream insertion operators for standard C++ containers.
 */

#include <cstddef>
#include <iostream>
#include <map>
#include <utility>
#include <vector>

namespace psl {

/**
 * @brief Optimizes standard C++ stream I/O operations for competitive programming.
 */
inline void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

} // namespace psl

#ifndef PSL_DISABLE_STREAM_OPERATORS
/**
 * @brief Streams a pair as `(first, second)`.
 * @complexity O(1)
 */
template <typename A, typename B>
std::ostream& operator<<(std::ostream& os, const std::pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

/**
 * @brief Streams a vector as `[a, b, c]`.
 * @complexity O(n)
 */
template <typename T> std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    os << '[';
    for (std::size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 < v.size()) {
            os << ", ";
        }
    }
    return os << ']';
}

/**
 * @brief Streams a map as `{k1: v1, k2: v2}`.
 * @complexity O(n)
 */
template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m) {
    os << '{';
    bool first = true;
    for (const auto& [key, val] : m) {
        if (!first) {
            os << ", ";
        }
        os << key << ": " << val;
        first = false;
    }
    return os << '}';
}
#endif // PSL_DISABLE_STREAM_OPERATORS
