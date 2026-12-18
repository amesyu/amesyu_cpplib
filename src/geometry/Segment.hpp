#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Line.hpp"

/**
 * @brief 線分・点との距離
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Segment.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
struct Segment {
    Point a, b;

    bool contains(Point p) const {
        if (equal(a, b)) return equal(a, p);
        return ccw(a, b, p) == 0 && sign(dot(a - p, b - p)) <= 0;
    }
};

inline Real distance(Segment s, Point p) {
    if (dot(p - s.a, s.b - s.a) <= 0) return distance(s.a, p);
    if (dot(p - s.b, s.a - s.b) <= 0) return distance(s.b, p);
    return distance(Line(s.a, s.b), p);
}
} // namespace geometry
