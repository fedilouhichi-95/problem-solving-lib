#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <psl/string/suffix_array.hpp>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

TEST_CASE("Suffix array and LCP known cases", "[string][suffix_array]") {
    REQUIRE(psl::suffix_array("").empty());
    REQUIRE(psl::suffix_array("a") == std::vector<int>{0});
    REQUIRE(psl::suffix_array("aaa") == std::vector<int>{2, 1, 0});
    REQUIRE(psl::suffix_array("banana") == std::vector<int>{5, 3, 1, 0, 4, 2});
    REQUIRE(psl::lcp_array("banana", psl::suffix_array("banana")) ==
            std::vector<int>{0, 1, 3, 0, 0, 2});
    REQUIRE(psl::lcp_array("aaa", psl::suffix_array("aaa")) == std::vector<int>{0, 1, 2});
    REQUIRE(psl::lcp_array("", {}).empty());

    REQUIRE_THROWS_AS(psl::lcp_array("abc", {0, 1}), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::lcp_array("abc", {0, 0, 1}), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::lcp_array("abc", {0, 1, 3}), std::invalid_argument);
}

TEST_CASE("Suffix array matches naive sorting on random strings",
          "[string][suffix_array][property]") {
    std::mt19937 rng(112233U);
    for (int iter = 0; iter < 60; ++iter) {
        const int n = iter % 35;
        std::string s;
        for (int i = 0; i < n; ++i)
            s.push_back(static_cast<char>('a' + (rng() % 4)));
        auto sa = psl::suffix_array(s);
        std::vector<int> expected(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i)
            expected[static_cast<std::size_t>(i)] = i;
        std::sort(expected.begin(), expected.end(), [&](int a, int b) {
            return s.compare(static_cast<std::size_t>(a), std::string::npos, s,
                             static_cast<std::size_t>(b), std::string::npos) < 0;
        });
        REQUIRE(sa == expected);
        auto lcp = psl::lcp_array(s, sa);
        REQUIRE(lcp.size() == static_cast<std::size_t>(n));
        for (int i = 1; i < n; ++i) {
            int a = sa[static_cast<std::size_t>(i - 1)];
            int b = sa[static_cast<std::size_t>(i)];
            int len = 0;
            while (a + len < n && b + len < n &&
                   s[static_cast<std::size_t>(a + len)] == s[static_cast<std::size_t>(b + len)]) {
                ++len;
            }
            REQUIRE(lcp[static_cast<std::size_t>(i)] == len);
        }
    }
}
