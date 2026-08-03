#pragma once

#include <vector>
#include <numeric>
#include <cstddef>
#include <stdexcept>

namespace psl {

/**
 * @class UnionFind
 * @brief Disjoint Set Union (DSU) data structure with path compression and union by size.
 *
 * Maintains a partition of a set of n elements into disjoint sets.
 */
class UnionFind {
public:
    /**
     * @brief Constructs a UnionFind structure with n elements (labeled 0 to n - 1).
     * @param n Number of elements.
     * @complexity O(n)
     */
    explicit UnionFind(std::size_t n)
        : parent_(n), sz_(n, 1), num_components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    /**
     * @brief Finds the representative (root) of the set containing element x with path compression.
     * @param x Element index (0-based).
     * @return Representative element index of the set containing x.
     * @throws std::out_of_range If x is not in [0, n - 1].
     * @complexity Amortized O(α(n)) where α is the inverse Ackermann function.
     */
    int find(int x) {
        if (x < 0 || static_cast<std::size_t>(x) >= parent_.size()) {
            throw std::out_of_range("UnionFind::find - Index out of bounds");
        }
        if (parent_[x] == x) {
            return x;
        }
        return parent_[x] = find(parent_[x]);
    }

    /**
     * @brief Unites the set containing element x with the set containing element y (union by size).
     * @param x Element index (0-based).
     * @param y Element index (0-based).
     * @return True if x and y were in different sets and have been merged; false if already in the same set.
     * @complexity Amortized O(α(n)) where α is the inverse Ackermann function.
     */
    bool unite(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);
        if (root_x == root_y) {
            return false;
        }
        if (sz_[root_x] < sz_[root_y]) {
            std::swap(root_x, root_y);
        }
        parent_[root_y] = root_x;
        sz_[root_x] += sz_[root_y];
        --num_components_;
        return true;
    }

    /**
     * @brief Checks if element x and element y belong to the same set.
     * @param x Element index (0-based).
     * @param y Element index (0-based).
     * @return True if x and y are in the same set, false otherwise.
     * @complexity Amortized O(α(n)) where α is the inverse Ackermann function.
     */
    [[nodiscard]] bool connected(int x, int y) {
        return find(x) == find(y);
    }

    /**
     * @brief Returns the size of the set containing element x.
     * @param x Element index (0-based).
     * @return Number of elements in the set containing x.
     * @complexity Amortized O(α(n)) where α is the inverse Ackermann function.
     */
    [[nodiscard]] int size(int x) {
        return sz_[find(x)];
    }

    /**
     * @brief Returns the current total number of disjoint sets (connected components).
     * @return Number of disjoint components.
     * @complexity O(1)
     */
    [[nodiscard]] std::size_t components() const noexcept {
        return num_components_;
    }

private:
    std::vector<int> parent_;
    std::vector<int> sz_;
    std::size_t num_components_;
};

// Aliases courts pour la programmation compétitive
using DSU = UnionFind;
using dsu = UnionFind;

} // namespace psl

