#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Circle.hpp"
#include "Segment.hpp"

/**
 * @brief Intersection
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Intersection.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
// 重なる線分は共通部分の両端を返す. 一致する直線・正半径の円は
// intersects が true, intersection は空列 (有限個の交点なし).
template <class T>
inline bool intersects(Line<T> a, Line<T> b) {
    return !parallel(a, b) || a.contains(b.a);
}

template <class T>
inline std::vector<Point<Real>> intersection(Line<T> a, Line<T> b) {
    if (parallel(a, b)) return {};
    Real t = Real(cross(b.a - a.a, b.dir())) / cross(a.dir(), b.dir());
    return {a.a + a.dir() * t};
}

template <class T>
inline bool intersects(Line<T> l, Segment<T> s) {
    return ccw(l.a, l.b, s.a) * ccw(l.a, l.b, s.b) <= 0;
}

template <class T>
inline std::vector<Point<Real>> intersection(Line<T> l, Segment<T> s) {
    if (!intersects(l, s)) return {};
    if (equal(s.a, s.b)) return {s.a};
    if (l.contains(s.a) && l.contains(s.b)) {
        auto [p, q] = std::minmax(s.a, s.b);
        return {p, q};
    }
    return intersection(l, Line<T>(s.a, s.b));
}

template <class T>
inline bool intersects(Segment<T> s, Segment<T> t) {
    if (s.contains(t.a) || s.contains(t.b) || t.contains(s.a) || t.contains(s.b)) return true;
    return ccw(s.a, s.b, t.a) * ccw(s.a, s.b, t.b) < 0 &&
           ccw(t.a, t.b, s.a) * ccw(t.a, t.b, s.b) < 0;
}

template <class T>
inline std::vector<Point<Real>> intersection(Segment<T> s, Segment<T> t) {
    if (!intersects(s, t)) return {};
    std::vector<Point<T>> ends;
    for (Point<T> p : {s.a, s.b, t.a, t.b})
        if (s.contains(p) && t.contains(p)) ends.push_back(p);
    if (ends.empty()) return intersection(Line<T>(s.a, s.b), Line<T>(t.a, t.b));
    std::sort(ends.begin(), ends.end());
    if (equal(ends.front(), ends.back())) return {ends.front()};
    return {ends.front(), ends.back()};
}

template <class T>
inline Real distance(Segment<T> s, Segment<T> t) {
    if (intersects(s, t)) return 0;
    return std::min({distance(s, t.a), distance(s, t.b), distance(t, s.a), distance(t, s.b)});
}

namespace detail {
// r² |v|² - cross(v, center - a)² は弦の半分の長さの二乗の |v|² 倍。
template <class T>
inline Wide<T> chord_discriminant(Circle<T> c, Line<T> l) {
    auto h = cross(l.dir(), c.center - l.a);
    if constexpr (std::is_integral_v<T>) {
        // 各項が __int128_t に収まること。
        [[maybe_unused]] constexpr Real limit = 0x1p127L;
        assert(Real(c.radius) * c.radius * Real(norm2(l.dir())) < limit);
        assert(Real(h) * Real(h) < limit);
    }
    return Wide<T>(c.radius) * c.radius * norm2(l.dir()) - h * h;
}
} // namespace detail

template <class T>
inline bool intersects(Circle<T> c, Line<T> l) {
    if constexpr (std::is_integral_v<T>) return detail::chord_discriminant(c, l) >= 0;
    return sign(distance(l, c.center) - c.radius) <= 0;
}

template <class T>
inline std::vector<Point<Real>> intersection(Circle<T> c, Line<T> l) {
    auto disc = detail::chord_discriminant(c, l);
    int cmp = sign(disc);
    if constexpr (std::is_floating_point_v<T>) cmp = sign(c.radius - distance(l, c.center));
    if (cmp < 0) return {};
    auto p = projection(l, c.center);
    if (cmp == 0) return {p};
    auto v = l.dir() * (std::sqrt(std::max(Real(0), Real(disc))) / norm2(l.dir()));
    return {p - v, p + v};
}

template <class T>
inline bool intersects(Circle<T> c, Segment<T> s) {
    int a = c.contains(s.a), b = c.contains(s.b);
    if (a * b <= 0) return true;
    if (a > 0 || equal(s.a, s.b)) return false;
    // 両端が円外なら、垂線の足が線分上にあるときだけ交わり得る。
    auto v = s.b - s.a;
    return dot(c.center - s.a, v) >= 0 && dot(c.center - s.b, v) <= 0 &&
           intersects(c, Line<T>(s.a, s.b));
}

template <class T>
inline std::vector<Point<Real>> intersection(Circle<T> c, Segment<T> s) {
    if (!intersects(c, s)) return {};
    if (equal(s.a, s.b)) return {s.a};
    auto points = intersection(c, Line<T>(s.a, s.b));
    if constexpr (std::is_integral_v<T>) {
        if (points.size() < 2) return points;
        // 2 交点は垂線の足の前後にある。端点が円周上なら進行方向も調べる。
        auto v = s.b - s.a;
        if (c.contains(s.a) > 0 || dot(c.center - s.a, v) < 0) return {points.back()};
        if (c.contains(s.b) > 0 || dot(c.center - s.b, v) > 0) return {points.front()};
    } else {
        auto dir = (s.b - s.a) / length(s.b - s.a);
        std::erase_if(points, [&](Point<Real> p) {
            return dot(p - s.a, dir) < -eps || dot(p - s.b, dir) > eps;
        });
    }
    return points;
}

template <class T>
inline bool intersects(Circle<T> a, Circle<T> b) {
    return detail::compare_radii(a, b, Wide<T>(a.radius) + b.radius) <= 0 &&
           detail::compare_radii(a, b, Wide<T>(a.radius) - b.radius) >= 0;
}

template <class T>
inline std::vector<Point<Real>> intersection(Circle<T> a, Circle<T> b) {
    auto sum = Wide<T>(a.radius) + b.radius, diff = Wide<T>(a.radius) - b.radius;
    int outer = detail::compare_radii(a, b, sum), inner = detail::compare_radii(a, b, diff);
    if (outer > 0 || inner < 0) return {};
    if (equal(a.center, b.center)) {
        if (sign(a.radius) == 0) return {a.center};
        return {};
    }
    auto v = b.center - a.center;
    auto d2 = norm2(v);
    auto p = a.center + v * (Real(d2 + diff * sum) / (2 * Real(d2)));
    if (!outer || !inner) return {p};
    Real h = std::sqrt(Real(sum * sum - d2) * Real(d2 - diff * diff)) / (2 * Real(d2));
    auto offset = perpendicular(v) * h;
    return {p - offset, p + offset};
}
} // namespace geometry
