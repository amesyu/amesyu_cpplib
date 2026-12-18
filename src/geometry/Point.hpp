#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 2 次元の点・ベクトル
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Point.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
using Real = long double;
inline constexpr Real eps = 1e-12L;

inline int sign(Real x) {
    return (x > eps) - (x < -eps);
}

struct Point {
    Real x = 0, y = 0;

    Point operator+(Point p) const { return {x + p.x, y + p.y}; }

    Point operator-(Point p) const { return {x - p.x, y - p.y}; }

    Point operator*(Real k) const { return {x * k, y * k}; }

    Point operator/(Real k) const {
        assert(k != 0);
        return {x / k, y / k};
    }

    bool operator==(const Point&) const = default;

    bool operator<(Point p) const { return std::tie(x, y) < std::tie(p.x, p.y); }
};

inline Real dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

inline Real cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

inline Real cross(Point a, Point b, Point c) {
    return cross(b - a, c - a);
}

inline Real norm2(Point a) {
    return dot(a, a);
}

inline Real length(Point a) {
    return std::hypot(a.x, a.y);
}

inline Real distance(Point a, Point b) {
    return length(a - b);
}

inline bool equal(Point a, Point b) {
    return distance(a, b) <= eps;
}

inline Point perpendicular(Point a) {
    return {-a.y, a.x};
}

inline Point rotate(Point a, Real rad) {
    return a * std::cos(rad) + perpendicular(a) * std::sin(rad);
}

// 反時計回り +1, 時計回り -1, 同一直線 0
inline int ccw(Point a, Point b, Point c) {
    return sign(cross(a, b, c));
}
} // namespace geometry
