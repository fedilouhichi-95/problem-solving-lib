#include <psl/psl.hpp>
#include <string>
#include <vector>

int main() {
    psl::dsu sets(3);
    if (!sets.unite(0, 1) || !sets.connected(0, 1) || sets.components() != 2) {
        return 1;
    }

    std::vector<std::vector<std::pair<int, long long>>> adj(2);
    adj[0] = {{1, 7}};
    if (psl::dijkstra(adj, 0)[1] != 7) {
        return 2;
    }

    psl::Combinatorics comb(6);
    if (comb.nCr(6, 2) != 15) {
        return 3;
    }

    if (psl::kmp_search("ababa", "aba") != std::vector<int>{0, 2}) {
        return 4;
    }

    return 0;
}
