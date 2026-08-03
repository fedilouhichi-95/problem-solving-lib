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
