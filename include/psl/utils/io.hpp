#pragma once

/**
 * @file io.hpp
 * @brief Fast I/O helpers and stream insertion operators for standard C++ containers.
 */

#include <iostream>
#include <vector>
#include <utility>
#include <map>

namespace psl {

/**
 * @brief Optimizes standard C++ stream I/O operations for competitive programming.
 */
inline void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

} // namespace psl

// Stream insertion operator overload for std::pair
template <typename A, typename B>
std::ostream& operator<<(std::ostream& os, const std::pair<A, B>& p);

// Stream insertion operator overload for std::vector
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v);

// Stream insertion operator overload for std::map
template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m);

template <typename A, typename B>
std::ostream& operator<<(std::ostream& os, const std::pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v) {
    os << '[';
    for (std::size_t i = 0; i < v.size(); ++i) {
        os << v[i];
        if (i + 1 < v.size()) {
            os << ", ";
        }
    }
    return os << ']';
}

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
