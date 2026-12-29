#pragma once

/**
 * @file suffix_array.hpp
 * @brief Suffix array construction via doubling and LCP array via Kasai's algorithm.
 */

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

namespace psl {

/**
 * @brief Computes the suffix array of a string.
 * @param s Input string.
 * @return Lexicographically sorted starting indices of all suffixes of s.
 * @complexity O(n log n) time, O(n) memory (doubling with counting sort).
 */
[[nodiscard]] inline std::vector<int> suffix_array(const std::string& s) {
    const int n = static_cast<int>(s.size());
    if (n == 0) {
        return {};
    }
    std::vector<int> sa(static_cast<std::size_t>(n));
    std::vector<int> rank(static_cast<std::size_t>(n));
    std::vector<int> tmp(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        sa[static_cast<std::size_t>(i)] = i;
        rank[static_cast<std::size_t>(i)] =
            static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    }

    int classes = 0;
    {
        const std::size_t alphabet = 256;
        std::vector<int> count(std::max(alphabet, static_cast<std::size_t>(n)), 0);
        for (int i = 0; i < n; ++i) {
            ++count[static_cast<std::size_t>(rank[static_cast<std::size_t>(i)])];
        }
        for (std::size_t i = 1; i < alphabet; ++i) {
            count[i] += count[i - 1];
        }
        for (int i = n - 1; i >= 0; --i) {
            const int r = rank[static_cast<std::size_t>(i)];
            sa[static_cast<std::size_t>(--count[static_cast<std::size_t>(r)])] = i;
        }
        classes = 1;
        tmp[static_cast<std::size_t>(sa[0])] = 0;
        for (int i = 1; i < n; ++i) {
            if (rank[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] !=
                rank[static_cast<std::size_t>(sa[static_cast<std::size_t>(i - 1)])]) {
                ++classes;
            }
            tmp[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] = classes - 1;
        }
        rank.swap(tmp);
    }

    std::vector<int> sa2(static_cast<std::size_t>(n));
    for (int k = 1; k < n && classes < n; k <<= 1) {
        int p = 0;
        for (int i = n - k; i < n; ++i) {
            sa2[static_cast<std::size_t>(p++)] = i;
        }
        for (int i = 0; i < n; ++i) {
            const int pos = sa[static_cast<std::size_t>(i)];
            if (pos >= k) {
                sa2[static_cast<std::size_t>(p++)] = pos - k;
            }
        }

        std::vector<int> count(static_cast<std::size_t>(classes), 0);
        for (int i = 0; i < n; ++i) {
            ++count[static_cast<std::size_t>(
                rank[static_cast<std::size_t>(sa2[static_cast<std::size_t>(i)])])];
        }
        for (int i = 1; i < classes; ++i) {
            count[static_cast<std::size_t>(i)] += count[static_cast<std::size_t>(i - 1)];
        }
        for (int i = n - 1; i >= 0; --i) {
            const int idx = sa2[static_cast<std::size_t>(i)];
            const int r = rank[static_cast<std::size_t>(idx)];
            sa[static_cast<std::size_t>(--count[static_cast<std::size_t>(r)])] = idx;
        }

        tmp[static_cast<std::size_t>(sa[0])] = 0;
        int new_classes = 1;
        for (int i = 1; i < n; ++i) {
            const int cur = sa[static_cast<std::size_t>(i)];
            const int prev = sa[static_cast<std::size_t>(i - 1)];
            const int cur_first = rank[static_cast<std::size_t>(cur)];
            const int prev_first = rank[static_cast<std::size_t>(prev)];
            const int cur_second = (cur + k < n) ? rank[static_cast<std::size_t>(cur + k)] : -1;
            const int prev_second = (prev + k < n) ? rank[static_cast<std::size_t>(prev + k)] : -1;
            if (cur_first != prev_first || cur_second != prev_second) {
                ++new_classes;
            }
            tmp[static_cast<std::size_t>(cur)] = new_classes - 1;
        }
        rank.swap(tmp);
        classes = new_classes;
    }

    return sa;
}

/**
 * @brief Computes the LCP array from a suffix array with Kasai's algorithm.
 * @param s Original string.
 * @param sa Suffix array of s (must be a permutation of [0, s.size())).
 * @return Vector lcp of size s.size() with lcp[0] = 0 and lcp[i] = LCP(sa[i-1], sa[i]).
 * @throws std::invalid_argument If sa is not a valid permutation of [0, s.size()).
 * @complexity O(n)
 */
[[nodiscard]] inline std::vector<int> lcp_array(const std::string& s, const std::vector<int>& sa) {
    const int n = static_cast<int>(s.size());
    if (static_cast<int>(sa.size()) != n) {
        throw std::invalid_argument("lcp_array - Suffix array size mismatch");
    }
    std::vector<char> seen(static_cast<std::size_t>(n), 0);
    for (int pos : sa) {
        if (pos < 0 || pos >= n || seen[static_cast<std::size_t>(pos)]) {
            throw std::invalid_argument("lcp_array - Invalid suffix array permutation");
        }
        seen[static_cast<std::size_t>(pos)] = 1;
    }
    std::vector<int> lcp(static_cast<std::size_t>(n), 0);
    if (n <= 1) {
        return lcp;
    }
    std::vector<int> rank(static_cast<std::size_t>(n), 0);
    for (int i = 0; i < n; ++i) {
        rank[static_cast<std::size_t>(sa[static_cast<std::size_t>(i)])] = i;
    }
    int h = 0;
    for (int i = 0; i < n; ++i) {
        const int r = rank[static_cast<std::size_t>(i)];
        if (r == 0) {
            h = 0;
            continue;
        }
        const int j = sa[static_cast<std::size_t>(r - 1)];
        while (i + h < n && j + h < n &&
               s[static_cast<std::size_t>(i + h)] == s[static_cast<std::size_t>(j + h)]) {
            ++h;
        }
        lcp[static_cast<std::size_t>(r)] = h;
        if (h > 0) {
            --h;
        }
    }
    return lcp;
}

} // namespace psl
