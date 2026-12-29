#include <catch2/catch_test_macros.hpp>
#include <psl/utils/io.hpp>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

TEST_CASE("Stream insertion operators for standard containers", "[utils][io]") {
    std::ostringstream out;

    out << std::pair<int, int>{1, 2};
    REQUIRE(out.str() == "(1, 2)");
    out.str("");
    out.clear();

    out << std::vector<int>{1, 2, 3};
    REQUIRE(out.str() == "[1, 2, 3]");
    out.str("");
    out.clear();

    out << std::vector<int>{};
    REQUIRE(out.str() == "[]");
    out.str("");
    out.clear();

    out << std::map<int, std::string>{{1, "a"}, {2, "b"}};
    REQUIRE(out.str() == "{1: a, 2: b}");
    out.str("");
    out.clear();

    out << std::map<int, int>{};
    REQUIRE(out.str() == "{}");
}
