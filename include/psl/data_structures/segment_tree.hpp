#pragma once

/**
 * @file segment_tree.hpp
 * @brief Generic Iterative Segment Tree implementation.
 *
 * @example Usage examples:
 *
 * // 1. Range Sum Query (RSQ):
 * struct SumMerge {
 *     int operator()(int a, int b) const { return a + b; }
 * };
 * std::vector<int> data = {1, 2, 3, 4, 5};
 * psl::SegmentTree<int, SumMerge> sum_st(data, 0); // 0 is identity element for addition
 * sum_st.update(2, 10); // data[2] becomes 10 -> {1, 2, 10, 4, 5}
 * int sum = sum_st.query(1, 4); // Sum over half-open range [1, 4) -> indices 1, 2, 3 -> returns 2
 * + 10 + 4 = 16
 *
 * // 2. Range Minimum Query (RMQ):
 * struct MinMerge {
 *     int operator()(int a, int b) const { return std::min(a, b); }
 * };
 * int inf = std::numeric_limits<int>::max();
 * psl::SegmentTree<int, MinMerge> min_st(data, inf);
 * min_st.update(1, -5);
 * int min_val = min_st.query(0, 3); // Min over half-open range [0, 3) -> indices 0, 1, 2 ->
 * returns -5
 */

#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @class SegmentTree
 * @brief Generic Segment Tree for point updates and range queries.
 *
 * @tparam T Type of data stored in the Segment Tree.
 * @tparam Merge Functor defining the binary merge operation on type T.
 */
template <typename T, typename Merge = std::plus<T>> class SegmentTree {
  public:
    /**
     * @brief Constructs a SegmentTree from a vector of initial data.
     * @param data Initial values array.
     * @param identity Neutral element for the Merge operation (e.g., 0 for sum, INF for min).
     * @param merge_op Functor specifying how to combine two nodes.
     * @complexity O(n) where n = data.size().
     */
    explicit SegmentTree(const std::vector<T>& data, T identity, Merge merge_op = Merge())
        : n_(data.size()), identity_(identity), merge_op_(merge_op),
          tree_(2 * data.size() + kPadding, identity_) {
        for (std::size_t i = 0; i < n_; ++i) {
            tree_[n_ + i] = data[i];
        }
        build();
    }

    /**
     * @brief Constructs a SegmentTree of size n filled with a default value.
     * @param n Size of the array.
     * @param identity Neutral element for the Merge operation.
     * @param initial_value Default value for all elements.
     * @param merge_op Functor specifying how to combine two nodes.
     * @complexity O(n)
     */
    SegmentTree(std::size_t n, T identity, const T& initial_value = T{}, Merge merge_op = Merge())
        : n_(n), identity_(identity), merge_op_(merge_op), tree_(2 * n + kPadding, initial_value) {
        for (std::size_t i = 0; i < n_; ++i) {
            tree_[n_ + i] = initial_value;
        }
        build();
    }

    /**
     * @brief Updates the value at a specific index.
     * @param idx 0-based index to update.
     * @param value New value to assign at data[idx].
     * @throws std::out_of_range If idx is out of bounds [0, n - 1].
     * @complexity O(log n)
     */
    void update(int idx, T value) {
        if (idx < 0 || static_cast<std::size_t>(idx) >= n_) {
            throw std::out_of_range("SegmentTree::update - Index out of bounds");
        }
        std::size_t p = static_cast<std::size_t>(idx) + n_;
        tree_[p] = value;
        for (p >>= 1; p > 0; p >>= 1) {
            tree_[p] = merge_op_(tree_[2 * p], tree_[2 * p + 1]);
        }
    }

    /**
     * @brief Queries the aggregated merge value over the semi-open range [l, r).
     * @param l Left bound (inclusive, 0-based).
     * @param r Right bound (exclusive, 0-based).
     * @return Aggregated result of merge_op over elements data[l] ... data[r - 1].
     * @throws std::out_of_range If l < 0, r > n, or l > r.
     * @note Range [l, r) is semi-open (index l is included, index r is excluded).
     * @complexity O(log n)
     */
    [[nodiscard]] T query(int l, int r) const {
        if (l < 0 || static_cast<std::size_t>(r) > n_ || l > r) {
            throw std::out_of_range("SegmentTree::query - Invalid range bounds [l, r)");
        }
        T res_left = identity_;
        T res_right = identity_;
        std::size_t left = static_cast<std::size_t>(l) + n_;
        std::size_t right = static_cast<std::size_t>(r) + n_;

        for (; left < right; left >>= 1, right >>= 1) {
            if (left & 1) {
                res_left = merge_op_(res_left, tree_.at(left));
                ++left;
            }
            if (right & 1) {
                res_right = merge_op_(tree_.at(right - 1), res_right);
                --right;
            }
        }
        return merge_op_(res_left, res_right);
    }

    /**
     * @brief Returns the size of the underlying array.
     * @return Number of elements.
     * @complexity O(1)
     */
    [[nodiscard]] std::size_t size() const noexcept { return n_; }

  private:
    // Padding keeps GCC 15's -Warray-bounds analysis from reporting a false positive on
    // tree_.at(right - 1) when the tree is inlined for a single-element input.
    static constexpr std::size_t kPadding = 2;

    void build() {
        if (n_ == 0) {
            return;
        }
        for (std::size_t i = n_ - 1; i > 0; --i) {
            tree_[i] = merge_op_(tree_[2 * i], tree_[2 * i + 1]);
        }
    }

    std::size_t n_;
    T identity_;
    Merge merge_op_;
    std::vector<T> tree_;
};

// Aliases courts pour la programmation compétitive
template <typename T, typename Merge = std::plus<T>> using SegTree = SegmentTree<T, Merge>;

template <typename T, typename Merge = std::plus<T>> using segtree = SegmentTree<T, Merge>;

} // namespace psl
