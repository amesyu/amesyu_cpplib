#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Intersection.hpp"

/**
 * @brief Polygon
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Polygon.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
template <class T = Integer>
using Polygon = std::vector<Point<T>>;

template <class T>
inline Wide<T> signed_area2(const Polygon<T>& p) {
    Wide<T> s = 0;
    for (int i = 1; i + 1 < int(p.size()); ++i) s += cross(p[0], p[i], p[i + 1]);
    return s;
}

template <class T>
inline Wide<T> area2(const Polygon<T>& p) {
    auto s = signed_area2(p);
    return s < 0 ? -s : s;
}

template <class T>
inline Real signed_area(const Polygon<T>& p) {
    return Real(signed_area2(p)) / 2;
}

template <class T>
inline Real area(const Polygon<T>& p) {
    return std::abs(signed_area(p));
}

// 内部 1, 境界 0, 外部 -1
template <class T>
inline int contains(const Polygon<T>& p, Point<T> q) {
    bool inside = false;
    int n = p.size();
    for (int i = 0; i < n; ++i) {
        Point<T> a = p[i], b = p[(i + 1) % n];
        if (Segment<T>{a, b}.contains(q)) return 0;
        if (a.y > b.y) std::swap(a, b);
        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0) inside = !inside;
    }
    return inside ? 1 : -1;
}

template <class T>
inline bool is_convex(const Polygon<T>& p) {
    int n = p.size(), direction = 0;
    for (int i = 0; i < n; ++i) {
        int d = ccw(p[i], p[(i + 1) % n], p[(i + 2) % n]);
        if (!d) continue;
        if (direction && d != direction) return false;
        direction = d;
    }
    return true;
}

// 3 頂点以上で、隣り合う辺が共有する頂点だけで接し、隣り合わない辺が交わらないか。O(N^2)
template <class T>
inline bool is_simple(const Polygon<T>& p) {
    int n = p.size();
    if (n < 3) return false;
    for (int i = 0; i < n; ++i) {
        Point<T> a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        if (equal(a, b)) return false;
        // 共有する頂点で折り返すと、隣り合う辺が重なる。
        if (ccw(a, b, c) == 0 && sign(dot(a - b, c - b)) > 0) return false;
        // 辺 i と辺 j (i + 2 <= j) は、辺 0 と辺 n - 1 を除いて隣り合わない。
        for (int j = i + 2; j < n - (i == 0); ++j)
            if (intersects(Segment<T>{a, b}, Segment<T>{p[j], p[(j + 1) % n]})) return false;
    }
    return true;
}
} // namespace geometry
