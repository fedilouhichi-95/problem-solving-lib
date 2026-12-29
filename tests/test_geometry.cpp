#include <catch2/catch_test_macros.hpp>
#include <psl/geometry/geometry.hpp>
#include <algorithm>
#include <random>
#include <vector>

TEST_CASE("Geometry basic operations and convex hull", "[geometry]") {
    psl::Point a{2, 3};
    psl::Point b{1, 1};
    REQUIRE(a + b == psl::Point{3, 4});
    REQUIRE(a - b == psl::Point{1, 2});
    REQUIRE(a == psl::Point{2, 3});
    REQUIRE(psl::dot(a, b) == 5);
    REQUIRE(psl::cross(a, b) == -1);
    REQUIRE(psl::cross(psl::Point{0, 0}, psl::Point{1, 0}, psl::Point{0, 1}) == 1);
    REQUIRE(psl::orientation(psl::Point{0, 0}, psl::Point{1, 0}, psl::Point{0, 1}) == 1);
    REQUIRE(psl::orientation(psl::Point{0, 0}, psl::Point{1, 0}, psl::Point{2, 0}) == 0);
    REQUIRE(psl::orientation(psl::Point{0, 0}, psl::Point{0, 1}, psl::Point{1, 0}) == -1);

    std::vector<psl::Point> square = {
        {1, 1}, {0, 0}, {1, 0}, {0, 1}, {0, 0}, {0, 1}
    };
    auto hull = psl::convex_hull(square);
    REQUIRE(hull == std::vector<psl::Point>{{0, 0}, {1, 0}, {1, 1}, {0, 1}});
    REQUIRE(psl::polygon_area2(hull) == 2);

    REQUIRE(psl::convex_hull({}).empty());
    REQUIRE(psl::convex_hull(std::vector<psl::Point>{{4, 5}}) == std::vector<psl::Point>{{4, 5}});
    REQUIRE(psl::convex_hull(std::vector<psl::Point>{{2, 2}, {1, 1}}) ==
            std::vector<psl::Point>{{1, 1}, {2, 2}});
    REQUIRE(psl::convex_hull(std::vector<psl::Point>{{0, 0}, {1, 0}, {2, 0}, {3, 0}}) ==
            std::vector<psl::Point>{{0, 0}, {3, 0}});
    REQUIRE(psl::polygon_area2({{1, 1}, {2, 1}, {3, 1}}) == 0);
}

TEST_CASE("Convex hull properties on random points", "[geometry][property]") {
    std::mt19937 rng(556677U);
    for (int iter = 0; iter < 60; ++iter) {
        const int n = 1 + (iter % 25);
        std::vector<psl::Point> points;
        for (int i = 0; i < n; ++i) {
            points.push_back({static_cast<long long>(rng() % 11) - 5,
                              static_cast<long long>(rng() % 11) - 5});
        }
        auto hull = psl::convex_hull(points);
        REQUIRE_FALSE(hull.empty());
        if (hull.size() >= 3) {
            REQUIRE(psl::polygon_area2(hull) > 0);
            const std::size_t h = hull.size();
            for (std::size_t i = 0; i < h; ++i) {
                const auto& prev = hull[(i + h - 1) % h];
                const auto& cur = hull[i];
                const auto& next = hull[(i + 1) % h];
                REQUIRE(psl::cross(prev, cur, next) > 0);
            }
            for (const auto& p : points) {
                const std::size_t hh = hull.size();
                for (std::size_t i = 0; i < hh; ++i) {
                    REQUIRE(psl::cross(hull[i], hull[(i + 1) % hh], p) >= 0);
                }
            }
        }
    }
}
