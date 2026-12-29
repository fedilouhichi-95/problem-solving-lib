#pragma once

/**
 * @file bfs_dfs.hpp
 * @brief Breadth-First Search (BFS) and Depth-First Search (DFS) graph traversal algorithms.
 */

#include <vector>
#include <queue>
#include <cstddef>
#include <stdexcept>

namespace psl {

/**
 * @brief Breadth-First Search (BFS) on an unweighted graph.
 * @param adj Adjacency list where adj[u] contains the neighbors of vertex u.
 * @param source Starting vertex index (0-based).
 * @return Vector of shortest distances from source to each vertex (-1 if unreachable).
 * @throws std::out_of_range If source is not in [0, adj.size() - 1].
 * @note Neighbors outside [0, V) are ignored.
 * @complexity O(V + E)
 */
[[nodiscard]] inline std::vector<int> bfs(const std::vector<std::vector<int>>& adj, int source) {
    std::size_t n = adj.size();
    if (source < 0 || static_cast<std::size_t>(source) >= n) {
        throw std::out_of_range("bfs - Source index out of bounds");
    }
    std::vector<int> dist(n, -1);
    std::queue<int> q;

    dist[source] = 0;
    q.push(source);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (v >= 0 && static_cast<std::size_t>(v) < n && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

/**
 * @brief Depth-First Search (DFS) traversal starting from a source vertex.
 * @param adj Adjacency list where adj[u] contains the neighbors of vertex u.
 * @param source Starting vertex index (0-based).
 * @return Vector of vertex indices in the order they were first visited.
 * @throws std::out_of_range If source is not in [0, adj.size() - 1].
 * @note Neighbors outside [0, V) are ignored.
 * @complexity O(V + E)
 */
[[nodiscard]] inline std::vector<int> dfs(const std::vector<std::vector<int>>& adj, int source) {
    std::size_t n = adj.size();
    if (source < 0 || static_cast<std::size_t>(source) >= n) {
        throw std::out_of_range("dfs - Source index out of bounds");
    }
    std::vector<int> order;
    order.reserve(n);
    std::vector<bool> visited(n, false);
    std::vector<int> stack;
    stack.push_back(source);

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();

        if (visited[u]) {
            continue;
        }
        visited[u] = true;
        order.push_back(u);

        for (auto it = adj[u].rbegin(); it != adj[u].rend(); ++it) {
            int v = *it;
            if (v >= 0 && static_cast<std::size_t>(v) < n && !visited[v]) {
                stack.push_back(v);
            }
        }
    }

    return order;
}

} // namespace psl
