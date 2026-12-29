#pragma once

/**
 * @file kmp.hpp
 * @brief Knuth-Morris-Pratt (KMP) string matching algorithm and prefix function (Pi table).
 *
 * @complexity Time: O(N) for prefix function, O(N + M) for pattern search. Space: O(N).
 *
 * @example Usage Example:
 * std::string text = "ababcabcabababd";
 * std::string pattern = "ababa";
 *
 * // 1. Compute Prefix Function (Pi table):
 * std::vector<int> pi = psl::kmp_prefix_function(pattern);
 *
 * // 2. Search for pattern occurrences in text:
 * std::vector<int> matches = psl::kmp_search(text, pattern);
 * // matches contains starting 0-based indices of pattern occurrences in text.
 */

#include <cstddef>
#include <string>
#include <vector>

namespace psl {

/**
 * @brief Computes the KMP prefix function (pi array) for a string.
 * @param s Input string.
 * @return Vector pi of size s.length(), where pi[i] is the length of the longest proper prefix of
 * s[0..i] that is also a suffix of s[0..i].
 * @complexity O(N) where N = s.length().
 */
[[nodiscard]] inline std::vector<int> kmp_prefix_function(const std::string& s) {
    std::size_t n = s.length();
    std::vector<int> pi(n, 0);
    for (std::size_t i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[static_cast<std::size_t>(j)]) {
            j = pi[static_cast<std::size_t>(j - 1)];
        }
        if (s[i] == s[static_cast<std::size_t>(j)]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

/**
 * @brief Searches for all occurrences of pattern in text using KMP algorithm.
 * @param text Target text string.
 * @param pattern Pattern string to search for.
 * @return Vector of starting 0-based indices where pattern appears in text.
 * @complexity O(N + M) where N = text.length(), M = pattern.length().
 */
[[nodiscard]] inline std::vector<int> kmp_search(const std::string& text,
                                                 const std::string& pattern) {
    if (pattern.empty() || text.length() < pattern.length()) {
        return {};
    }

    std::vector<int> pi = kmp_prefix_function(pattern);
    std::vector<int> matches;

    std::size_t n = text.length();
    std::size_t m = pattern.length();
    int j = 0;

    for (std::size_t i = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[static_cast<std::size_t>(j)]) {
            j = pi[static_cast<std::size_t>(j - 1)];
        }
        if (text[i] == pattern[static_cast<std::size_t>(j)]) {
            j++;
        }
        if (static_cast<std::size_t>(j) == m) {
            matches.push_back(static_cast<int>(i - m + 1));
            j = pi[m - 1];
        }
    }

    return matches;
}

} // namespace psl
