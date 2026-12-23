#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Circle.hpp"

/**
 * @brief MinimumEnclosingCircle
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/MinimumEnclosingCircle.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace geometry {
template <class T = Integer>
inline Circle<Real> minimum_enclosing_circle(const std::vector<Point<T>>& points) {
    if (points.empty()) return {{}, 0};
    if constexpr (std::is_integral_v<T>) {
        // 座標差が 2e9 以下なら、内外判定の 4 次式は __int128_t に収まる。
        auto [xl, xr] = std::minmax_element(points.begin(), points.end(),
                                            [](Point<T> a, Point<T> b) { return a.x < b.x; });
        auto [yl, yr] = std::minmax_element(points.begin(), points.end(),
                                            [](Point<T> a, Point<T> b) { return a.y < b.y; });
        assert(Wide<T>(xr->x) - xl->x <= 2000000000 && Wide<T>(yr->y) - yl->y <= 2000000000);
    }
    auto p = points;
    std::mt19937 rng(std::random_device{}());
    std::shuffle(p.begin(), p.end(), rng);

    // 座標の絶対値に比べて半径が小さいときの丸め誤差を抑える。
    auto origin = p[0];
    for (auto& x : p) x = x - origin;

    // 円を決める 3 点を a, a + u, a + v とする。直径の場合は v = 0。
    Point<T> a{}, u{}, v{};
    Wide<T> det = 0;
    auto center = [&]() -> Point<Real> {
        if (det == 0) return a + u / 2;
        auto x = Wide<T>(v.y) * norm2(u) - Wide<T>(u.y) * norm2(v);
        auto y = Wide<T>(u.x) * norm2(v) - Wide<T>(v.x) * norm2(u);
        return a + Point<Real>{Real(x), Real(y)} / (2 * Real(det));
    };
    Point<Real> o{};
    Real r2 = 0;
    auto set_circle = [&](Point<T> x, Point<T> y, Point<T> z) {
        det = cross(x, y, z);
        if (det == 0) {
            auto [lo, hi] = std::minmax({x, y, z});
            x = z = lo;
            y = hi;
        }
        a = x;
        u = y - x;
        v = z - x;
        if constexpr (std::is_floating_point_v<T>) {
            o = center();
            r2 = norm2(o - a);
        }
    };
    auto inside = [&](Point<T> x) {
        if constexpr (std::is_integral_v<T>) {
            auto w = x - a;
            if (det == 0) return dot(w, w - u) <= 0;
            // 外心の分母を払って距離の二乗を比較する。
            auto d = norm2(w) * det - norm2(u) * cross(w, v) - norm2(v) * cross(u, w);
            return sign(d) * sign(det) <= 0;
        } else {
            constexpr Real tol = 32 * std::numeric_limits<Real>::epsilon();
            return norm2(x - o) <= r2 * (1 + tol);
        }
    };

    // 円外の点を見つけるたびに、その点を円周上に固定して前の点を調べ直す。
    for (int i = 1; i < int(p.size()); ++i) {
        if (inside(p[i])) continue;
        set_circle(p[i], p[i], p[i]);
        for (int j = 0; j < i; ++j) {
            if (inside(p[j])) continue;
            set_circle(p[i], p[j], p[i]);
            for (int k = 0; k < j; ++k)
                if (!inside(p[k])) set_circle(p[i], p[j], p[k]);
        }
    }
    Circle<Real> c(center() + origin, 0);
    // 中心を元の座標に戻す際の丸めも含め、全点が収まる半径にする。
    for (auto x : points) c.radius = std::max(c.radius, distance(c.center, Point<Real>(x)));
    return c;
}
} // namespace geometry
