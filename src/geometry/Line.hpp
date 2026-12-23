#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief Line
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Line.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
template <class T = Integer>
struct Line {
    Point<T> a, b;

    Line(Point<T> a, Point<T> b) : a(a), b(b) { assert(!equal(a, b)); }

    Point<T> dir() const { return b - a; }

    bool contains(Point<T> p) const { return ccw(a, b, p) == 0; }
};

template <class T>
inline bool parallel(Line<T> a, Line<T> b) {
    return sign(cross(a.dir(), b.dir())) == 0;
}

template <class T>
inline bool orthogonal(Line<T> a, Line<T> b) {
    return sign(dot(a.dir(), b.dir())) == 0;
}

template <class T>
inline Point<Real> projection(Line<T> l, std::type_identity_t<Point<T>> p) {
    Point<T> v = l.dir();
    return l.a + v * (Real(dot(p - l.a, v)) / norm2(v));
}

template <class T>
inline Point<Real> reflection(Line<T> l, std::type_identity_t<Point<T>> p) {
    return projection(l, p) * 2 - p;
}

template <class T>
inline Real distance(Line<T> l, std::type_identity_t<Point<T>> p) {
    return std::abs(Real(cross(l.dir(), p - l.a))) / length(l.dir());
}

template <class T>
inline Real distance(Line<T> a, Line<T> b) {
    return parallel(a, b) ? distance(a, b.a) : 0;
}
} // namespace geometry
