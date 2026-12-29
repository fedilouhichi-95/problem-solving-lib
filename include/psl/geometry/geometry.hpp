#pragma once

/**
 * @file geometry.hpp
 * @brief 2D integer geometry primitives and Andrew's convex hull.
 */

#include <algorithm>
#include <cstddef>
#include <vector>

namespace psl {

/**
 * @struct Point
 * @brief 2D integer point / vector.
 */
struct Point {
    long long x{0}; ///< X coordinate.
    long long y{0}; ///< Y coordinate.
};

/**
 * @brief Equality comparison of two points.
 * @complexity O(1)
 */
inline bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

/**
 * @brief Lexicographic ordering by (x, y).
 * @complexity O(1)
 */
inline bool operator<(const Point& a, const Point& b) {
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}

/**
 * @brief Vector addition.
 * @complexity O(1)
 */
inline Point operator+(const Point& a, const Point& b) {
    return {a.x + b.x, a.y + b.y};
}

/**
 * @brief Vector subtraction.
 * @complexity O(1)
 */
inline Point operator-(const Point& a, const Point& b) {
    return {a.x - b.x, a.y - b.y};
}

/**
 * @brief 2D cross product of vectors a and b.
 * @note Coordinates should stay within about 1e9 to avoid long long overflow.
 * @complexity O(1)
 */
inline long long cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}

/**
 * @brief Cross product (a - o) x (b - o), positive for a counter-clockwise turn.
 * @complexity O(1)
 */
inline long long cross(const Point& o, const Point& a, const Point& b) {
    return cross(a - o, b - o);
}

/**
 * @brief Dot product of vectors a and b.
 * @complexity O(1)
 */
inline long long dot(const Point& a, const Point& b) {
    return a.x * b.x + a.y * b.y;
}

/**
 * @brief Orientation of the triplet (o, a, b): 1 = CCW, -1 = CW, 0 = collinear.
 * @complexity O(1)
 */
inline int orientation(const Point& o, const Point& a, const Point& b) {
    const long long value = cross(o, a, b);
    return (value > 0) - (value < 0);
}

/**
 * @brief Computes the convex hull of a set of points with Andrew's monotone chain.
 * @param points Input points (may contain duplicates and collinear points).
 * @return Hull vertices in counter-clockwise order starting from the lexicographically smallest
 *         point, with duplicate and intermediate collinear points removed.
 * @note For collinear inputs, returns the two extreme endpoints.
 * @complexity O(n log n)
 */
[[nodiscard]] inline std::vector<Point> convex_hull(std::vector<Point> points) {
    std::sort(points.begin(), points.end());
    points.erase(std::unique(points.begin(), points.end()), points.end());
    if (points.size() <= 1) {
        return points;
    }

    std::vector<Point> lower;
    lower.reserve(points.size());
    for (const Point& p : points) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size() - 2], lower[lower.size() - 1], p) <= 0) {
            lower.pop_back();
        }
        lower.push_back(p);
    }

    std::vector<Point> upper;
    upper.reserve(points.size());
    for (std::size_t i = points.size(); i-- > 0;) {
        const Point& p = points[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size() - 2], upper[upper.size() - 1], p) <= 0) {
            upper.pop_back();
        }
        upper.push_back(p);
    }

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

/**
 * @brief Returns twice the signed area of a polygon via the shoelace sum.
 * @param poly Polygon vertices in order.
 * @return Twice the signed area (positive for counter-clockwise orientation); 0 for fewer than 3
 * points.
 * @complexity O(n)
 */
[[nodiscard]] inline long long polygon_area2(const std::vector<Point>& poly) {
    if (poly.size() < 3) {
        return 0;
    }
    long long area = 0;
    for (std::size_t i = 0; i < poly.size(); ++i) {
        area += cross(poly[i], poly[(i + 1) % poly.size()]);
    }
    return area;
}

} // namespace psl
