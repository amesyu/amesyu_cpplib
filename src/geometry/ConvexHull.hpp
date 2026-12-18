#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Polygon.hpp"

/**
 * @brief 凸包 (反時計回り, O(n log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/ConvexHull.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
// Monotone Chain. keep_collinear=true で辺上の点を残す.
inline Polygon convex_hull(Polygon p, bool keep_collinear = false) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    int n = p.size();
    if (n <= 2) return p;
    if (keep_collinear &&
        std::all_of(p.begin(), p.end(), [&](Point x) { return !ccw(p.front(), p.back(), x); }))
        return p;
    Polygon hull;
    for (int pass = 0; pass < 2; ++pass) {
        int start = hull.size();
        for (Point x : p) {
            while (int(hull.size()) >= start + 2) {
                int d = ccw(hull[hull.size() - 2], hull.back(), x);
                if (d > 0 || (keep_collinear && !d)) break;
                hull.pop_back();
            }
            hull.push_back(x);
        }
        hull.pop_back();
        std::reverse(p.begin(), p.end());
    }
    return hull;
}

inline Polygon graham_scan(Polygon p) {
    if (p.empty()) return p;
    auto first = std::min_element(p.begin(), p.end(), [](Point a, Point b) {
        return std::tie(a.y, a.x) < std::tie(b.y, b.x);
    });
    std::iter_swap(first, p.begin());
    Point o = p.front();
    std::sort(p.begin() + 1, p.end(), [o](Point a, Point b) {
        Real d = cross(o, a, b);
        if (d != 0) return d > 0;
        return norm2(a - o) < norm2(b - o);
    });
    p.erase(std::unique(p.begin(), p.end()), p.end());
    Polygon h;
    for (auto x : p) {
        while (h.size() >= 2 && ccw(h[h.size() - 2], h.back(), x) <= 0) h.pop_back();
        h.push_back(x);
    }
    return h;
}
} // namespace geometry
