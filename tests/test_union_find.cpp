#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/union_find.hpp>
#include <stdexcept>

TEST_CASE("UnionFind basic operations", "[data_structures][union_find]") {
    psl::UnionFind dsu(5);
    REQUIRE(dsu.components() == 5);
    REQUIRE(dsu.size(0) == 1);

    CHECK_FALSE(dsu.connected(0, 1));
    CHECK(dsu.unite(0, 1));
    CHECK(dsu.connected(0, 1));
    CHECK(dsu.components() == 4);
    CHECK(dsu.size(0) == 2);
    CHECK(dsu.size(1) == 2);

    CHECK_FALSE(dsu.unite(0, 1)); // Already connected

    dsu.unite(2, 3);
    dsu.unite(1, 2);
    CHECK(dsu.connected(0, 3));
    CHECK(dsu.size(0) == 4);
    CHECK(dsu.components() == 2);

    REQUIRE_THROWS_AS(dsu.find(10), std::out_of_range);
}
