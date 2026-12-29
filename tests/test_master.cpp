#include <catch2/catch_test_macros.hpp>
#include <psl/psl.hpp>
#include <string>
#include <vector>

TEST_CASE("Master header exposes core modules", "[master]") {
    psl::dsu dsu(3);
    REQUIRE(dsu.unite(0, 1));
    REQUIRE(dsu.connected(0, 1));

    psl::segtree<int> st(std::vector<int>{1, 2, 3}, 0);
    REQUIRE(st.query(0, 3) == 6);

    std::vector<std::vector<std::pair<int, long long>>> adj(2);
    adj[0] = {{1, 4}};
    REQUIRE(psl::dijkstra(adj, 0)[1] == 4);

    psl::Combinatorics comb(5);
    REQUIRE(comb.nCr(5, 2) == 10);

    REQUIRE(psl::kmp_search("abcabc", "bc") == std::vector<int>{1, 4});
    REQUIRE(psl::MOD == 1'000'000'007LL);
    REQUIRE(psl::INF == std::numeric_limits<long long>::max() / 2);
}
