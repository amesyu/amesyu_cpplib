#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ConvexHull.hpp"

/**
 * @brief 回転キャリパー法 (凸多角形の直径, O(n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/RotatingCalipers.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
// convex_hull の出力 (辺上の中間点なし) に対して最遠点対の添字を返す.
inline std::pair<int, int> rotating_calipers(const Polygon& p) {
    int n = p.size();
    assert(n > 0);
    if (n <= 2) return {0, n - 1};
    std::pair<int, int> ans{0, 1};
    Real best = norm2(p[0] - p[1]);
    auto check = [&](int i, int j) {
        Real d = norm2(p[i] - p[j]);
        if (d > best) best = d, ans = {i, j};
    };
    for (int i = 0, j = 1; i < n; ++i) {
        int k = (i + 1) % n;
        auto height = [&](int v) { return std::abs(cross(p[i], p[k], p[v])); };
        while (height((j + 1) % n) > height(j)) j = (j + 1) % n;
        check(i, j);
        check(k, j);
    }
    return ans;
}

inline Real convex_diameter(const Polygon& p) {
    if (p.empty()) return 0;
    auto [i, j] = rotating_calipers(p);
    return distance(p[i], p[j]);
}
} // namespace geometry
