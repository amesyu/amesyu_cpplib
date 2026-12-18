#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Circle.hpp"
#include "Segment.hpp"

/**
 * @brief 直線・線分・円周の交差判定と交点
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Intersection.hpp
 * @date 2026-12-18 22:59 (JST)
 * @commit ec19782
 */
namespace geometry {
// 重なる線分は共通部分の両端を返す. 一致する直線・正半径の円は
// intersects が true, intersection は空列 (有限個の交点なし).
inline bool intersects(Line a, Line b) {
    return !parallel(a, b) || a.contains(b.a);
}

inline std::vector<Point> intersection(Line a, Line b) {
    if (parallel(a, b)) return {};
    Real t = cross(b.a - a.a, b.dir()) / cross(a.dir(), b.dir());
    return {a.a + a.dir() * t};
}

inline bool intersects(Line l, Segment s) {
    return ccw(l.a, l.b, s.a) * ccw(l.a, l.b, s.b) <= 0;
}

inline std::vector<Point> intersection(Line l, Segment s) {
    if (!intersects(l, s)) return {};
    if (equal(s.a, s.b)) return {s.a};
    if (l.contains(s.a) && l.contains(s.b)) return {s.a, s.b};
    return intersection(l, Line(s.a, s.b));
}

inline bool intersects(Segment s, Segment t) {
    if (s.contains(t.a) || s.contains(t.b) || t.contains(s.a) || t.contains(s.b)) return true;
    return ccw(s.a, s.b, t.a) * ccw(s.a, s.b, t.b) < 0 &&
           ccw(t.a, t.b, s.a) * ccw(t.a, t.b, s.b) < 0;
}

inline std::vector<Point> intersection(Segment s, Segment t) {
    if (!intersects(s, t)) return {};
    std::vector<Point> ends;
    for (Point p : {s.a, s.b, t.a, t.b})
        if (s.contains(p) && t.contains(p)) ends.push_back(p);
    if (ends.empty()) return intersection(Line(s.a, s.b), Line(t.a, t.b));
    std::sort(ends.begin(), ends.end());
    if (equal(ends.front(), ends.back())) return {ends.front()};
    return {ends.front(), ends.back()};
}

inline Real distance(Segment s, Segment t) {
    if (intersects(s, t)) return 0;
    return std::min({distance(s, t.a), distance(s, t.b), distance(t, s.a), distance(t, s.b)});
}

inline bool intersects(Circle c, Line l) {
    return sign(distance(l, c.center) - c.radius) <= 0;
}

inline std::vector<Point> intersection(Circle c, Line l) {
    if (!intersects(c, l)) return {};
    Point p = projection(l, c.center);
    Real d = distance(p, c.center);
    if (!sign(d - c.radius)) return {p};
    Point v =
        l.dir() * (std::sqrt(std::max(Real(0), c.radius * c.radius - d * d)) / length(l.dir()));
    return {p - v, p + v};
}

inline std::vector<Point> intersection(Circle c, Segment s) {
    if (equal(s.a, s.b))
        return c.contains(s.a) == 0 ? std::vector<Point>{s.a} : std::vector<Point>{};
    auto points = intersection(c, Line(s.a, s.b));
    // 直線上にあることは既知。外積を再計算せず、線分方向の距離で両端を判定する。
    Point dir = (s.b - s.a) / length(s.b - s.a);
    std::erase_if(points, [&](Point p) {
        return dot(p - s.a, dir) < -eps || dot(p - s.b, dir) > eps;
    });
    return points;
}

inline bool intersects(Circle c, Segment s) {
    return sign(distance(s, c.center) - c.radius) <= 0 &&
           (c.contains(s.a) <= 0 || c.contains(s.b) <= 0);
}

inline bool intersects(Circle a, Circle b) {
    Real d = distance(a.center, b.center);
    return sign(d - a.radius - b.radius) <= 0 && sign(d - std::abs(a.radius - b.radius)) >= 0;
}

inline std::vector<Point> intersection(Circle a, Circle b) {
    if (!intersects(a, b)) return {};
    Real d = distance(a.center, b.center);
    if (d <= eps) {
        if (a.radius <= eps) return {a.center};
        return {};
    }
    Real x = (d * d + (a.radius - b.radius) * (a.radius + b.radius)) / (2 * d);
    Point v = (b.center - a.center) / d;
    Point p = a.center + v * x;
    if (!sign(d - a.radius - b.radius) || !sign(d - std::abs(a.radius - b.radius))) return {p};
    Point offset = perpendicular(v) * std::sqrt(std::max(Real(0), a.radius * a.radius - x * x));
    return {p - offset, p + offset};
}
} // namespace geometry
