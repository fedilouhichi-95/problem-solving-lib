#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/fenwick_tree.hpp>
#include <stdexcept>
#include <vector>

TEST_CASE("FenwickTree prefix sum and range sum", "[data_structures][fenwick_tree]") {
    std::vector<long long> data = {10, 20, 30, 40, 50};
    psl::FenwickTree bit(data);

    REQUIRE(bit.prefix_sum(0) == 10);
    REQUIRE(bit.prefix_sum(2) == 60);
    REQUIRE(bit.prefix_sum(4) == 150);

    REQUIRE(bit.range_sum(1, 4) == 90); // 20 + 30 + 40
    REQUIRE(bit.range_sum(0, 5) == 150);

    bit.update(2, 5); // data[2] becomes 35
    REQUIRE(bit.prefix_sum(2) == 65);
    REQUIRE(bit.range_sum(1, 4) == 95);
}

TEST_CASE("FenwickTree edge cases", "[data_structures][fenwick_tree]") {
    psl::FenwickTree empty(0);
    REQUIRE(empty.size() == 0);
    REQUIRE(empty.range_sum(0, 0) == 0);
    REQUIRE_THROWS_AS(empty.update(0, 1), std::out_of_range);
    REQUIRE_THROWS_AS(empty.prefix_sum(0), std::out_of_range);

    psl::FenwickTree zeros(3);
    REQUIRE(zeros.size() == 3);
    REQUIRE(zeros.prefix_sum(2) == 0);
    REQUIRE(zeros.range_sum(1, 1) == 0);
    REQUIRE_THROWS_AS(zeros.range_sum(0, 4), std::out_of_range);
    REQUIRE_THROWS_AS(zeros.range_sum(2, 1), std::out_of_range);
    REQUIRE_THROWS_AS(zeros.prefix_sum(-1), std::out_of_range);
    REQUIRE_THROWS_AS(zeros.update(-1, 1), std::out_of_range);
    REQUIRE_THROWS_AS(zeros.update(3, 1), std::out_of_range);

    zeros.update(1, 5);
    zeros.update(1, -8);
    REQUIRE(zeros.prefix_sum(1) == -3);
    REQUIRE(zeros.range_sum(0, 2) == -3);
    REQUIRE(zeros.range_sum(2, 3) == 0);
}
