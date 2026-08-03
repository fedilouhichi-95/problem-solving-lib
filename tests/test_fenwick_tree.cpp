#include <catch2/catch_test_macros.hpp>
#include <psl/data_structures/fenwick_tree.hpp>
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
