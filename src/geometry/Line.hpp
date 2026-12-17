#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "Point.hpp"

/**
 * @brief 直線・射影・反射
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
namespace geometry {
struct Line {
    Point a, b;

    Line(Point a, Point b) : a(a), b(b) { assert(!equal(a, b)); }

    Point dir() const { return b - a; }

    bool contains(Point p) const { return ccw(a, b, p) == 0; }
};

inline bool parallel(Line a, Line b) {
    return sign(cross(a.dir(), b.dir())) == 0;
}

inline bool orthogonal(Line a, Line b) {
    return sign(dot(a.dir(), b.dir())) == 0;
}

inline Point projection(Line l, Point p) {
    Point v = l.dir();
    return l.a + v * (dot(p - l.a, v) / norm2(v));
}

inline Point reflection(Line l, Point p) {
    return projection(l, p) * 2 - p;
}

inline Real distance(Line l, Point p) {
    return std::abs(cross(l.dir(), p - l.a)) / length(l.dir());
}

inline Real distance(Line a, Line b) {
    return parallel(a, b) ? distance(a, b.a) : 0;
}
} // namespace geometry
