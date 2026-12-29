#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/sparse_table.hpp>
#include <stdexcept>
#include <vector>

struct MinFunctor {
    int operator()(int a, int b) const { return std::min(a, b); }
};

TEST_CASE("SparseTable Range Minimum Query", "[data_structures][sparse_table]") {
    std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6};
    psl::SparseTable<int, MinFunctor> st(data);

    REQUIRE(st.query(0, 8) == 1);
    REQUIRE(st.query(2, 4) == 1);
    REQUIRE(st.query(4, 6) == 5);
    REQUIRE(st.query(5, 8) == 2);
    REQUIRE(st.query(0, 1) == 3);
}

struct MaxFunctor {
    int operator()(int a, int b) const { return std::max(a, b); }
};

TEST_CASE("SparseTable edge cases", "[data_structures][sparse_table]") {
    psl::SparseTable<int> empty(std::vector<int>{});
    REQUIRE(empty.size() == 0);
    REQUIRE_THROWS_AS(empty.query(0, 1), std::out_of_range);
    REQUIRE_THROWS_AS(empty.query(0, 0), std::out_of_range);

    psl::SparseTable<int> single(std::vector<int>{42});
    REQUIRE(single.size() == 1);
    REQUIRE(single.query(0, 1) == 42);

    psl::SparseTable<int, MaxFunctor> max_table(std::vector<int>{3, 1, 4, 2});
    REQUIRE(max_table.query(0, 4) == 4);
    REQUIRE(max_table.query(1, 3) == 4);
    REQUIRE(max_table.query(2, 4) == 4);
    REQUIRE_THROWS_AS(max_table.query(-1, 2), std::out_of_range);
    REQUIRE_THROWS_AS(max_table.query(0, 5), std::out_of_range);
    REQUIRE_THROWS_AS(max_table.query(1, 1), std::out_of_range);
    REQUIRE_THROWS_AS(max_table.query(3, 2), std::out_of_range);
}
