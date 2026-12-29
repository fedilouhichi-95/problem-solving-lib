#include <catch2/catch_test_macros.hpp>
#include <psl/string/kmp.hpp>
#include <psl/string/z_function.hpp>
#include <vector>
#include <string>

TEST_CASE("KMP search and prefix function", "[string][kmp]") {
    std::string text = "ababcabcabababd";
    std::string pattern = "ababa";

    auto matches = psl::kmp_search(text, pattern);
    REQUIRE(matches == std::vector<int>{8});

    std::string text2 = "aaaaa";
    std::string pattern2 = "aa";
    auto matches2 = psl::kmp_search(text2, pattern2);
    REQUIRE(matches2 == std::vector<int>{0, 1, 2, 3});
}

TEST_CASE("Z-function", "[string][z_function]") {
    std::string s = "aabcaabxaaaz";
    auto z = psl::z_function(s);
    REQUIRE(z[0] == 0);
    REQUIRE(z[1] == 1);
    REQUIRE(z[4] == 3);
    REQUIRE(z[8] == 2);
}

TEST_CASE("KMP edge cases", "[string][kmp]") {
    REQUIRE(psl::kmp_prefix_function("ababa") == std::vector<int>{0, 0, 1, 2, 3});
    REQUIRE(psl::kmp_prefix_function("").empty());
    REQUIRE(psl::kmp_prefix_function("a") == std::vector<int>{0});

    REQUIRE(psl::kmp_search("", "").empty());
    REQUIRE(psl::kmp_search("abc", "").empty());
    REQUIRE(psl::kmp_search("", "a").empty());
    REQUIRE(psl::kmp_search("abc", "abcd").empty());
    REQUIRE(psl::kmp_search("abc", "d").empty());
    REQUIRE(psl::kmp_search("abc", "abc") == std::vector<int>{0});
    REQUIRE(psl::kmp_search("aaaa", "a") == std::vector<int>{0, 1, 2, 3});
    REQUIRE(psl::kmp_search("ababa", "aba") == std::vector<int>{0, 2});
}

TEST_CASE("Z-function edge cases", "[string][z_function]") {
    REQUIRE(psl::z_function("").empty());
    REQUIRE(psl::z_function("a") == std::vector<int>{0});
    REQUIRE(psl::z_function("aaaa") == std::vector<int>{0, 3, 2, 1});
    REQUIRE(psl::z_function("abcd") == std::vector<int>{0, 0, 0, 0});
    REQUIRE(psl::z_function("abacaba") == std::vector<int>{0, 0, 1, 0, 3, 0, 1});
}
