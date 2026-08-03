#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/sparse_table.hpp>
#include <vector>
#include <algorithm>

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
