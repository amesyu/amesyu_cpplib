#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Line.hpp"

/**
 * @brief Segment
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Segment.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace geometry {
template <class T = Integer>
struct Segment {
    Point<T> a, b;

    bool contains(Point<T> p) const {
        if (equal(a, b)) return equal(a, p);
        return ccw(a, b, p) == 0 && sign(dot(a - p, b - p)) <= 0;
    }
};

template <class T>
inline Real distance(Segment<T> s, std::type_identity_t<Point<T>> p) {
    if (dot(p - s.a, s.b - s.a) <= 0) return distance(s.a, p);
    if (dot(p - s.b, s.a - s.b) <= 0) return distance(s.b, p);
    return distance(Line<T>(s.a, s.b), p);
}
} // namespace geometry
