#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ArgSort.hpp"
#include "Polygon.hpp"

/**
 * @brief ConvexHull
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/ConvexHull.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
// Monotone Chain. keep_collinear=true で辺上の点を残す.
template <class T = Integer>
inline Polygon<T> convex_hull(Polygon<T> p, bool keep_collinear = false) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    int n = p.size();
    if (n <= 2) return p;
    if (keep_collinear &&
        std::all_of(p.begin(), p.end(), [&](Point<T> x) { return !ccw(p.front(), p.back(), x); }))
        return p;
    Polygon<T> hull;
    for (int pass = 0; pass < 2; ++pass) {
        int start = hull.size();
        for (Point<T> x : p) {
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

template <class T = Integer>
inline Polygon<T> graham_scan(Polygon<T> p) {
    if (p.empty()) return p;
    auto first = std::min_element(p.begin(), p.end(), [](Point<T> a, Point<T> b) {
        return std::tie(a.y, a.x) < std::tie(b.y, b.x);
    });
    arg_sort(p, *first);
    p.erase(std::unique(p.begin(), p.end()), p.end());
    Polygon<T> h;
    for (auto x : p) {
        while (h.size() >= 2 && ccw(h[h.size() - 2], h.back(), x) <= 0) h.pop_back();
        h.push_back(x);
    }
    return h;
}
} // namespace geometry
