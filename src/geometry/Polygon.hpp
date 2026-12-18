#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Segment.hpp"

/**
 * @brief 多角形 (符号付き面積・内外判定・凸性)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Polygon.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
using Polygon = std::vector<Point>;

inline Real signed_area(const Polygon& p) {
    Real s = 0;
    for (int i = 1; i + 1 < int(p.size()); ++i) s += cross(p[0], p[i], p[i + 1]);
    return s / 2;
}

inline Real area(const Polygon& p) {
    return std::abs(signed_area(p));
}

// 内部 1, 境界 0, 外部 -1
inline int contains(const Polygon& p, Point q) {
    bool inside = false;
    int n = p.size();
    for (int i = 0; i < n; ++i) {
        Point a = p[i], b = p[(i + 1) % n];
        if (Segment{a, b}.contains(q)) return 0;
        if (a.y > b.y) std::swap(a, b);
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0) inside = !inside;
    }
    return inside ? 1 : -1;
}

inline bool is_convex(const Polygon& p) {
    int n = p.size(), direction = 0;
    for (int i = 0; i < n; ++i) {
        int d = ccw(p[i], p[(i + 1) % n], p[(i + 2) % n]);
        if (!d) continue;
        if (direction && d != direction) return false;
        direction = d;
    }
    return true;
}
} // namespace geometry
