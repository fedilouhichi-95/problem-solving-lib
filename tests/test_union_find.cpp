#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/union_find.hpp>
#include <stdexcept>
#include <cstddef>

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

TEST_CASE("UnionFind edge cases", "[data_structures][union_find]") {
    psl::UnionFind empty(0);
    REQUIRE(empty.components() == 0);
    REQUIRE_THROWS_AS(empty.find(0), std::out_of_range);
    REQUIRE_THROWS_AS(empty.find(-1), std::out_of_range);
    REQUIRE_THROWS_AS(empty.size(0), std::out_of_range);

    psl::UnionFind one(1);
    REQUIRE(one.components() == 1);
    REQUIRE(one.size(0) == 1);
    REQUIRE_FALSE(one.unite(0, 0));
    REQUIRE_THROWS_AS(one.find(-1), std::out_of_range);

    psl::UnionFind two(2);
    REQUIRE_THROWS_AS(two.unite(0, 2), std::out_of_range);
    REQUIRE(two.unite(1, 0));
    REQUIRE(two.size(1) == 2);
    REQUIRE(two.components() == 1);
}
