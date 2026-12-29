#pragma once

/**
 * @file lca.hpp
 * @brief Lowest Common Ancestor queries with binary lifting.
 */

#include <algorithm>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <vector>

namespace psl {

/**
 * @class LCA
 * @brief Preprocesses a rooted tree for O(log n) Lowest Common Ancestor queries.
 *
 * The tree is treated as undirected; root defaults to 0. The input must be a
 * connected tree. Build complexity: O(n log n), memory O(n log n).
 */
class LCA {
  public:
    /**
     * @brief Builds binary-lifting tables for the given tree.
     * @param tree Adjacency list of an undirected tree.
     * @param root Root vertex (default 0).
     * @throws std::out_of_range If root is outside [0, n).
     * @throws std::invalid_argument If the tree is not connected from root.
     * @complexity O(n log n)
     */
    explicit LCA(const std::vector<std::vector<int>>& tree, int root = 0)
        : n_(static_cast<int>(tree.size())), depth_(tree.size(), -1) {
        if (root < 0 || static_cast<std::size_t>(root) >= tree.size()) {
            throw std::out_of_range("LCA - Root index out of bounds");
        }

        std::vector<int> parent(tree.size(), root);
        std::queue<int> q;
        depth_[static_cast<std::size_t>(root)] = 0;
        parent[static_cast<std::size_t>(root)] = root;
        q.push(root);
        int visited = 0;

        while (!q.empty()) {
            const int u = q.front();
            q.pop();
            ++visited;
            for (int v : tree[static_cast<std::size_t>(u)]) {
                if (v < 0 || static_cast<std::size_t>(v) >= tree.size() ||
                    depth_[static_cast<std::size_t>(v)] != -1) {
                    continue;
                }
                depth_[static_cast<std::size_t>(v)] = depth_[static_cast<std::size_t>(u)] + 1;
                parent[static_cast<std::size_t>(v)] = u;
                q.push(v);
            }
        }

        if (visited != n_) {
            throw std::invalid_argument("LCA - Tree must be connected");
        }

        log_ = 1;
        while ((1LL << log_) <= static_cast<long long>(n_)) {
            ++log_;
        }

        up_.assign(static_cast<std::size_t>(log_),
                   std::vector<int>(static_cast<std::size_t>(n_), root));
        up_[0] = parent;
        for (int k = 1; k < log_; ++k) {
            for (int v = 0; v < n_; ++v) {
                up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(v)] =
                    up_[static_cast<std::size_t>(k - 1)][static_cast<std::size_t>(
                        up_[static_cast<std::size_t>(k - 1)][static_cast<std::size_t>(v)])];
            }
        }
    }

    /**
     * @brief Returns the lowest common ancestor of u and v.
     * @throws std::out_of_range If u or v is outside [0, n).
     * @complexity O(log n)
     */
    [[nodiscard]] int query(int u, int v) const {
        check_vertex(u);
        check_vertex(v);
        int a = u;
        int b = v;
        if (depth_[static_cast<std::size_t>(a)] < depth_[static_cast<std::size_t>(b)]) {
            std::swap(a, b);
        }
        a = lift(a, depth_[static_cast<std::size_t>(a)] - depth_[static_cast<std::size_t>(b)]);
        if (a == b) {
            return a;
        }
        for (int k = log_ - 1; k >= 0; --k) {
            const int pa = up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(a)];
            const int pb = up_[static_cast<std::size_t>(k)][static_cast<std::size_t>(b)];
            if (pa != pb) {
                a = pa;
                b = pb;
            }
        }
        return up_[0][static_cast<std::size_t>(a)];
    }

    /**
     * @brief Returns the depth of v relative to the root (root has depth 0).
     * @throws std::out_of_range If v is outside [0, n).
     * @complexity O(1)
     */
    [[nodiscard]] int depth(int v) const {
        check_vertex(v);
        return depth_[static_cast<std::size_t>(v)];
    }

    /**
     * @brief Returns the k-th ancestor of v, or -1 if k exceeds its depth.
     * @throws std::out_of_range If v is outside [0, n).
     * @throws std::invalid_argument If k < 0.
     * @complexity O(log n)
     */
    [[nodiscard]] int kth_ancestor(int v, int k) const {
        check_vertex(v);
        if (k < 0) {
            throw std::invalid_argument("LCA::kth_ancestor - k must be non-negative");
        }
        if (k > depth_[static_cast<std::size_t>(v)]) {
            return -1;
        }
        return lift(v, k);
    }

    /**
     * @brief Returns the number of edges on the path between u and v.
     * @throws std::out_of_range If u or v is outside [0, n).
     * @complexity O(log n)
     */
    [[nodiscard]] int distance(int u, int v) const {
        const int ancestor = query(u, v);
        return depth_[static_cast<std::size_t>(u)] + depth_[static_cast<std::size_t>(v)] -
               2 * depth_[static_cast<std::size_t>(ancestor)];
    }

  private:
    void check_vertex(int v) const {
        if (v < 0 || v >= n_) {
            throw std::out_of_range("LCA - Vertex index out of bounds");
        }
    }

    int lift(int v, int k) const {
        for (int step = 0; k > 0; ++step, k >>= 1) {
            if (k & 1) {
                v = up_[static_cast<std::size_t>(step)][static_cast<std::size_t>(v)];
            }
        }
        return v;
    }

    int n_;
    int log_{1};
    std::vector<int> depth_;
    std::vector<std::vector<int>> up_;
};

} // namespace psl
