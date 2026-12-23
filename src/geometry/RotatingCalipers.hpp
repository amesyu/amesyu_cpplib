#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ConvexHull.hpp"

/**
 * @brief RotatingCalipers
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/RotatingCalipers.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace geometry {
// convex_hull の出力 (辺上の中間点なし) に対して最遠点対の添字を返す.
template <class T>
inline std::pair<int, int> rotating_calipers(const Polygon<T>& p) {
    int n = p.size();
    assert(n > 0);
    if (n <= 2) {
        assert(n == 1 || !equal(p[0], p[1]));
        return {0, n - 1};
    }
    // 反時計回りで辺上の中間点や重複点がないこと。実数では誤差を考えて向きだけ調べる。
    for (int i = 0; i < n; ++i) {
        [[maybe_unused]] int d = ccw(p[i], p[(i + 1) % n], p[(i + 2) % n]);
        if constexpr (std::is_integral_v<T>) assert(d > 0);
        else assert(d >= 0);
    }
    std::pair<int, int> ans{0, 1};
    auto best = norm2(p[0] - p[1]);
    auto check = [&](int i, int j) {
        auto d = norm2(p[i] - p[j]);
        if (d > best) best = d, ans = {i, j};
    };
    for (int i = 0, j = 1; i < n; ++i) {
        int k = (i + 1) % n;
        auto height = [&](int v) { return cross(p[i], p[k], p[v]); };
        while (height((j + 1) % n) > height(j)) j = (j + 1) % n;
        check(i, j);
        check(k, j);
    }
    return ans;
}

template <class T>
inline Real convex_diameter(const Polygon<T>& p) {
    if (p.empty()) return 0;
    auto [i, j] = rotating_calipers(p);
    return distance(p[i], p[j]);
}
} // namespace geometry
