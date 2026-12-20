#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Circle.hpp"

/**
 * @brief 最小包含円 (乱択逐次構築法, 期待 O(n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/MinimumEnclosingCircle.hpp
 * @date 2026-12-20 19:07 (JST)
 * @commit f2e7c53
 */
namespace geometry {
inline Circle minimum_enclosing_circle(const std::vector<Point>& points) {
    if (points.empty()) return {{}, 0};
    auto p = points;
    std::mt19937 rng(std::random_device{}());
    std::shuffle(p.begin(), p.end(), rng);

    // 座標の絶対値に比べて半径が小さいときの丸め誤差を抑える。
    Point origin = p[0];
    for (auto& x : p) x = x - origin;
    Circle c({}, 0);
    auto inside = [&](Point x) {
        constexpr Real tol = 32 * std::numeric_limits<Real>::epsilon();
        return norm2(x - c.center) <= c.radius * c.radius * (1 + tol);
    };
    auto diameter = [](Point a, Point b) {
        return Circle((a + b) / 2, distance(a, b) / 2);
    };
    auto circumcircle = [&](Point a, Point b, Point d) {
        Point u = b - a, v = d - a;
        Real det = cross(u, v);
        if (det == 0) {
            auto [lo, hi] = std::minmax({a, b, d});
            return diameter(lo, hi);
        }
        Point offset = (perpendicular(u) * norm2(v) - perpendicular(v) * norm2(u)) / (2 * det);
        return Circle(a + offset, length(offset));
    };

    // 円外の点を見つけるたびに、その点を円周上に固定して前の点を調べ直す。
    for (int i = 1; i < int(p.size()); ++i) {
        if (inside(p[i])) continue;
        c = Circle(p[i], 0);
        for (int j = 0; j < i; ++j) {
            if (inside(p[j])) continue;
            c = diameter(p[i], p[j]);
            for (int k = 0; k < j; ++k)
                if (!inside(p[k])) c = circumcircle(p[i], p[j], p[k]);
        }
    }
    c.center = c.center + origin;
    // 中心を元の座標に戻す際の丸めも含め、全点が収まる半径にする。
    c.radius = 0;
    for (Point x : points) c.radius = std::max(c.radius, distance(c.center, x));
    return c;
}
} // namespace geometry
