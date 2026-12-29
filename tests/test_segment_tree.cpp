#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <limits>
#include <psl/data_structures/segment_tree.hpp>
#include <stdexcept>
#include <string>
#include <vector>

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

TEST_CASE("SegmentTree handles empty and single-element inputs",
          "[data_structures][segment_tree]") {
    std::vector<int> empty;
    psl::SegmentTree<int, SumMerge> from_empty(empty, 0);
    REQUIRE(from_empty.size() == 0);
    REQUIRE(from_empty.query(0, 0) == 0);
    REQUIRE_THROWS_AS(from_empty.update(0, 1), std::out_of_range);

    psl::SegmentTree<int, SumMerge> zero_sized(0, 0);
    REQUIRE(zero_sized.size() == 0);
    REQUIRE(zero_sized.query(0, 0) == 0);
    REQUIRE_THROWS_AS(zero_sized.update(0, 1), std::out_of_range);

    psl::SegmentTree<int, SumMerge> singleton(std::vector<int>{7}, 0);
    REQUIRE(singleton.size() == 1);
    REQUIRE(singleton.query(0, 1) == 7);
    singleton.update(0, 9);
    REQUIRE(singleton.query(0, 1) == 9);
}

TEST_CASE("SegmentTree validation and non-commutative merge", "[data_structures][segment_tree]") {
    psl::SegmentTree<int, SumMerge> st(4, 0, 7);
    REQUIRE(st.query(0, 4) == 28);
    REQUIRE(st.query(1, 1) == 0);
    REQUIRE_THROWS_AS(st.query(-1, 2), std::out_of_range);
    REQUIRE_THROWS_AS(st.query(0, 5), std::out_of_range);
    REQUIRE_THROWS_AS(st.query(3, 2), std::out_of_range);
    REQUIRE_THROWS_AS(st.update(-1, 1), std::out_of_range);
    REQUIRE_THROWS_AS(st.update(4, 1), std::out_of_range);

    struct Concat {
        std::string operator()(const std::string& a, const std::string& b) const { return a + b; }
    };
    std::vector<std::string> words = {"a", "bc", "d", "ef", "g"};
    psl::SegmentTree<std::string, Concat> text(words, "");
    REQUIRE(text.query(0, 5) == "abcdefg");
    REQUIRE(text.query(1, 4) == "bcdef");
    REQUIRE(text.query(2, 5) == "defg");
    text.update(3, "XY");
    REQUIRE(text.query(1, 4) == "bcdXY");
    REQUIRE(text.query(0, 5) == "abcdXYg");
}
