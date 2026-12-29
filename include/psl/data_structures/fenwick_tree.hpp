#pragma once

/**
 * @file fenwick_tree.hpp
 * @brief Binary Indexed Tree (Fenwick Tree) implementation for point updates and prefix sums.
 */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @class FenwickTree
 * @brief 0-indexed Fenwick Tree (Binary Indexed Tree) operating on 64-bit integers.
 */
class FenwickTree {
  public:
    /**
     * @brief Constructs an empty FenwickTree of size n (all elements initialized to 0).
     * @param n Size of the array.
     * @complexity O(n)
     */
    explicit FenwickTree(std::size_t n) : n_(n), tree_(n + 1, 0) {}

    /**
     * @brief Constructs a FenwickTree from an initial vector in O(n) time.
     * @param data Initial values vector.
     * @complexity O(n)
     */
    explicit FenwickTree(const std::vector<long long>& data)
        : n_(data.size()), tree_(data.size() + 1, 0) {
        for (std::size_t i = 0; i < n_; ++i) {
            tree_[i + 1] += data[i];
            const std::size_t idx = i + 1;
            const std::size_t lowbit = idx & (~idx + 1);
            std::size_t parent = idx + lowbit;
            if (parent <= n_) {
                tree_[parent] += tree_[i + 1];
            }
        }
    }

    /**
     * @brief Adds delta to the element at 0-based index idx.
     * @param idx 0-based element index.
     * @param delta Value to add to data[idx].
     * @throws std::out_of_range If idx is out of bounds [0, n - 1].
     * @complexity O(log n)
     */
    void update(int idx, long long delta) {
        if (idx < 0 || static_cast<std::size_t>(idx) >= n_) {
            throw std::out_of_range("FenwickTree::update - Index out of bounds");
        }
        for (std::size_t i = static_cast<std::size_t>(idx) + 1; i <= n_; i += i & (~i + 1)) {
            tree_[i] += delta;
        }
    }

    /**
     * @brief Computes the prefix sum of elements from index 0 to idx (inclusive).
     * @param idx 0-based element index.
     * @return Sum of data[0] + ... + data[idx].
     * @throws std::out_of_range If idx is out of bounds [0, n - 1].
     * @complexity O(log n)
     */
    [[nodiscard]] long long prefix_sum(int idx) const {
        if (idx < 0 || static_cast<std::size_t>(idx) >= n_) {
            throw std::out_of_range("FenwickTree::prefix_sum - Index out of bounds");
        }
        long long sum = 0;
        for (std::size_t i = static_cast<std::size_t>(idx) + 1; i > 0; i -= i & (~i + 1)) {
            sum += tree_[i];
        }
        return sum;
    }

    /**
     * @brief Computes the range sum over the semi-open range [l, r).
     * @param l Left 0-based bound (inclusive).
     * @param r Right 0-based bound (exclusive).
     * @return Sum of data[l] + ... + data[r - 1].
     * @throws std::out_of_range If l < 0, r > n, or l > r.
     * @note Range [l, r) is semi-open (l is included, r is excluded).
     * @complexity O(log n)
     */
    [[nodiscard]] long long range_sum(int l, int r) const {
        if (l < 0 || static_cast<std::size_t>(r) > n_ || l > r) {
            throw std::out_of_range("FenwickTree::range_sum - Invalid range bounds [l, r)");
        }
        if (l == r) {
            return 0;
        }
        long long sum_r = prefix_sum(r - 1);
        long long sum_l = (l > 0) ? prefix_sum(l - 1) : 0;
        return sum_r - sum_l;
    }

    /**
     * @brief Returns the size of the FenwickTree.
     * @return Number of elements.
     * @complexity O(1)
     */
    [[nodiscard]] std::size_t size() const noexcept { return n_; }

  private:
    std::size_t n_;
    std::vector<long long> tree_;
};

// Aliases courts pour la programmation compétitive
using BIT = FenwickTree;
using bit = FenwickTree;

} // namespace psl
