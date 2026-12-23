#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief ArgSort
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/ArgSort.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
// 偏角 (-π, π] の昇順。同じ偏角なら基準点に近い順。零ベクトルの偏角は 0。
template <class T>
inline void arg_sort(std::vector<Point<T>>& p, Point<T> origin = {}) {
    auto group = [](Point<T> v) {
        if (v.y < 0) return 0;
        if (v.y == 0 && v.x >= 0) return 1;
        return 2;
    };
    std::sort(p.begin(), p.end(), [&](Point<T> a, Point<T> b) {
        a = a - origin;
        b = b - origin;
        if (group(a) != group(b)) return group(a) < group(b);
        auto d = cross(a, b);
        if (d != 0) return d > 0;
        return norm2(a) < norm2(b);
    });
}
} // namespace geometry
