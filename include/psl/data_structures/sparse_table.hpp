#pragma once

/**
 * @file sparse_table.hpp
 * @brief Sparse Table implementation for static range queries with idempotent functions (e.g. min,
 * max, gcd).
 *
 * @example Usage example (Range Minimum Query):
 *
 * struct MinMerge {
 *     int operator()(int a, int b) const { return std::min(a, b); }
 * };
 *
 * std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6};
 * psl::SparseTable<int, MinMerge> st(data);
 * int min_val = st.query(2, 6); // Min over half-open range [2, 6) -> indices 2, 3, 4, 5 -> returns
 * 1
 */

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @struct DefaultMin
 * @brief Default merge functor performing std::min for SparseTable.
 */
template <typename T> struct DefaultMin {
    constexpr T operator()(const T& a, const T& b) const { return std::min(a, b); }
};

/**
 * @class SparseTable
 * @brief Sparse Table data structure supporting O(1) range queries for idempotent operations.
 *
 * @tparam T Element type.
 * @tparam Merge Idempotent binary operation (e.g. min, max, gcd). Must satisfy Merge(x, x) = x.
 */
template <typename T, typename Merge = DefaultMin<T>> class SparseTable {
  public:
    /**
     * @brief Constructs a SparseTable from a vector of data in O(n log n) time.
     * @param data Input array.
     * @param merge_op Idempotent binary merge operator.
     * @complexity O(n log n)
     */
    explicit SparseTable(const std::vector<T>& data, Merge merge_op = Merge())
        : n_(data.size()), merge_op_(merge_op) {
        if (n_ == 0)
            return;

        log_table_.resize(n_ + 1);
        log_table_[1] = 0;
        for (std::size_t i = 2; i <= n_; ++i) {
            log_table_[i] = log_table_[i / 2] + 1;
        }

        std::size_t k = log_table_[n_] + 1;
        table_.assign(k, std::vector<T>(n_));
        table_[0] = data;

        for (std::size_t j = 1; j < k; ++j) {
            std::size_t len = 1ULL << (j - 1);
            for (std::size_t i = 0; i + (1ULL << j) <= n_; ++i) {
                table_[j][i] = merge_op_(table_[j - 1][i], table_[j - 1][i + len]);
            }
        }
    }

    /**
     * @brief Queries the idempotent merge operator over the semi-open range [l, r).
     * @param l Left bound (inclusive, 0-based).
     * @param r Right bound (exclusive, 0-based).
     * @return Aggregated result of merge_op over elements data[l] ... data[r - 1].
     * @throws std::out_of_range If l < 0, r > n, or l >= r.
     * @note Range [l, r) is semi-open (index l included, index r excluded). The operator Merge MUST
     * be idempotent.
     * @complexity O(1)
     */
    [[nodiscard]] T query(int l, int r) const {
        if (l < 0 || static_cast<std::size_t>(r) > n_ || l >= r) {
            throw std::out_of_range("SparseTable::query - Invalid range bounds [l, r)");
        }
        std::size_t len = static_cast<std::size_t>(r - l);
        std::size_t k = log_table_[len];
        return merge_op_(table_[k][l], table_[k][r - (1ULL << k)]);
    }

    /**
     * @brief Returns the size of the underlying array.
     * @return Number of elements.
     * @complexity O(1)
     */
    [[nodiscard]] std::size_t size() const noexcept { return n_; }

  private:
    std::size_t n_{0};
    Merge merge_op_;
    std::vector<std::size_t> log_table_;
    std::vector<std::vector<T>> table_;
};

// Aliases courts pour la programmation compétitive
template <typename T, typename Merge = DefaultMin<T>> using sparse_table = SparseTable<T, Merge>;

} // namespace psl
