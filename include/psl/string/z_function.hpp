#pragma once

/**
 * @file z_function.hpp
 * @brief Z-algorithm for computing the Z-array of a string.
 *
 * @complexity Time: O(N) where N = s.length(). Space: O(N).
 *
 * @example Usage Example:
 * std::string s = "aabcaabxaaaz";
 * std::vector<int> z = psl::z_function(s);
 * // z[i] is the length of the longest common prefix between s and the suffix of s starting at
 * index i.
 * // z[0] = 0.
 */

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace psl {

/**
 * @brief Computes the Z-function for a given string s.
 * @param s Input string.
 * @return Vector z of size s.length() where z[i] is the length of the longest common prefix between
 * s and s[i..n-1] (z[0] = 0).
 * @complexity O(N) where N = s.length().
 */
[[nodiscard]] inline std::vector<int> z_function(const std::string& s) {
    std::size_t n = s.length();
    std::vector<int> z(n, 0);
    int l = 0;
    int r = 0;

    for (int i = 1; i < static_cast<int>(n); ++i) {
        if (i < r) {
            z[i] = std::min(r - i, z[i - l]);
        }
        while (i + z[i] < static_cast<int>(n) &&
               s[static_cast<std::size_t>(z[i])] == s[static_cast<std::size_t>(i + z[i])]) {
            z[i]++;
        }
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

} // namespace psl
