#pragma once

/**
 * @file dinic.hpp
 * @brief Dinic's maximum flow algorithm with minimum cut extraction.
 */

#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cstddef>

namespace psl {

/**
 * @class Dinic
 * @brief Computes maximum flow and minimum cut in directed capacitated networks.
 */
class Dinic {
public:
    using Cap = long long;

    /**
     * @brief Constructs an empty network with n vertices.
     * @throws std::invalid_argument If n < 0.
     * @complexity O(n)
     */
    explicit Dinic(int n) : n_(n), graph_(n >= 0 ? static_cast<std::size_t>(n) : 0U) {
        if (n < 0) {
            throw std::invalid_argument("Dinic - Number of vertices must be non-negative");
        }
    }

    /**
     * @brief Adds a directed edge from -> to with the given capacity.
     * @throws std::out_of_range If from or to is outside [0, n).
     * @throws std::invalid_argument If capacity < 0.
     * @note Self-loops (from == to) are ignored. Parallel edges are supported.
     * @complexity O(1) amortized
     */
    void add_edge(int from, int to, Cap cap) {
        if (from < 0 || from >= n_ || to < 0 || to >= n_) {
            throw std::out_of_range("Dinic::add_edge - Vertex index out of bounds");
        }
        if (cap < 0) {
            throw std::invalid_argument("Dinic::add_edge - Capacity must be non-negative");
        }
        if (from == to) {
            return;
        }
        Edge forward{to, static_cast<int>(graph_[static_cast<std::size_t>(to)].size()), cap};
        Edge backward{from, static_cast<int>(graph_[static_cast<std::size_t>(from)].size()), 0};
        graph_[static_cast<std::size_t>(from)].push_back(forward);
        graph_[static_cast<std::size_t>(to)].push_back(backward);
    }

    /**
     * @brief Computes the maximum flow from source to sink.
     * @throws std::out_of_range If source or sink is outside [0, n).
     * @throws std::invalid_argument If source == sink.
     * @complexity O(V^2 E)
     */
    [[nodiscard]] Cap max_flow(int source, int sink) {
        if (source < 0 || source >= n_ || sink < 0 || sink >= n_) {
            throw std::out_of_range("Dinic::max_flow - Vertex index out of bounds");
        }
        if (source == sink) {
            throw std::invalid_argument("Dinic::max_flow - Source and sink must differ");
        }
        level_.assign(static_cast<std::size_t>(n_), -1);
        ptr_.assign(static_cast<std::size_t>(n_), 0);

        Cap flow = 0;
        while (bfs(source, sink)) {
            std::fill(ptr_.begin(), ptr_.end(), 0);
            while (true) {
                const Cap pushed = dfs(source, sink, std::numeric_limits<Cap>::max());
                if (pushed == 0) {
                    break;
                }
                flow += pushed;
            }
        }
        return flow;
    }

    /**
     * @brief Returns vertices reachable from source in the residual graph.
     * @throws std::out_of_range If source is outside [0, n).
     * @note Meaningful after max_flow(source, sink); yields the source side of a minimum cut.
     * @complexity O(V + E)
     */
    [[nodiscard]] std::vector<char> min_cut(int source) const {
        if (source < 0 || source >= n_) {
            throw std::out_of_range("Dinic::min_cut - Vertex index out of bounds");
        }
        std::vector<char> reachable(static_cast<std::size_t>(n_), 0);
        std::queue<int> q;
        reachable[static_cast<std::size_t>(source)] = 1;
        q.push(source);
        while (!q.empty()) {
            const int u = q.front();
            q.pop();
            for (const Edge& edge : graph_[static_cast<std::size_t>(u)]) {
                if (edge.cap > 0 && !reachable[static_cast<std::size_t>(edge.to)]) {
                    reachable[static_cast<std::size_t>(edge.to)] = 1;
                    q.push(edge.to);
                }
            }
        }
        return reachable;
    }

    /**
     * @brief Returns the number of vertices.
     * @complexity O(1)
     */
    [[nodiscard]] int size() const noexcept {
        return n_;
    }

private:
    struct Edge {
        int to;
        int rev;
        Cap cap;
    };

    bool bfs(int source, int sink) {
        std::fill(level_.begin(), level_.end(), -1);
        std::queue<int> q;
        level_[static_cast<std::size_t>(source)] = 0;
        q.push(source);
        while (!q.empty()) {
            const int u = q.front();
            q.pop();
            for (const Edge& edge : graph_[static_cast<std::size_t>(u)]) {
                if (edge.cap > 0 && level_[static_cast<std::size_t>(edge.to)] == -1) {
                    level_[static_cast<std::size_t>(edge.to)] =
                        level_[static_cast<std::size_t>(u)] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level_[static_cast<std::size_t>(sink)] != -1;
    }

    Cap dfs(int v, int sink, Cap pushed) {
        if (pushed == 0) {
            return 0;
        }
        if (v == sink) {
            return pushed;
        }
        const std::size_t vertex = static_cast<std::size_t>(v);
        for (int& cid = ptr_[vertex]; cid < static_cast<int>(graph_[vertex].size()); ++cid) {
            Edge& edge = graph_[vertex][static_cast<std::size_t>(cid)];
            if (edge.cap <= 0 || level_[static_cast<std::size_t>(edge.to)] != level_[vertex] + 1) {
                continue;
            }
            const Cap tr = dfs(edge.to, sink, std::min(pushed, edge.cap));
            if (tr == 0) {
                continue;
            }
            edge.cap -= tr;
            graph_[static_cast<std::size_t>(edge.to)][static_cast<std::size_t>(edge.rev)].cap += tr;
            return tr;
        }
        return 0;
    }

    int n_;
    std::vector<std::vector<Edge>> graph_;
    std::vector<int> level_;
    std::vector<int> ptr_;
};

} // namespace psl
