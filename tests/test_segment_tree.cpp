#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/segment_tree.hpp>
#include <vector>
#include <algorithm>
#include <limits>

struct SumMerge {
    int operator()(int a, int b) const { return a + b; }
};

struct MinMerge {
    int operator()(int a, int b) const { return std::min(a, b); }
};

TEST_CASE("SegmentTree Range Sum Query", "[data_structures][segment_tree]") {
    std::vector<int> data = {1, 2, 3, 4, 5};
    psl::SegmentTree<int, SumMerge> st(data, 0);

    REQUIRE(st.query(0, 5) == 15);
    REQUIRE(st.query(1, 4) == 9); // 2 + 3 + 4
    REQUIRE(st.query(2, 3) == 3);

    st.update(2, 10); // data becomes {1, 2, 10, 4, 5}
    REQUIRE(st.query(0, 5) == 22);
    REQUIRE(st.query(1, 4) == 16);
}

TEST_CASE("SegmentTree Range Minimum Query", "[data_structures][segment_tree]") {
    std::vector<int> data = {5, 2, 8, 1, 9, 3};
    int inf = std::numeric_limits<int>::max();
    psl::SegmentTree<int, MinMerge> st(data, inf);

    REQUIRE(st.query(0, 6) == 1);
    REQUIRE(st.query(0, 3) == 2);
    REQUIRE(st.query(4, 6) == 3);

    st.update(3, 10); // data becomes {5, 2, 8, 10, 9, 3}
    REQUIRE(st.query(0, 6) == 2);
    REQUIRE(st.query(2, 5) == 8);
}
