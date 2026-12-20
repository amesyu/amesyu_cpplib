#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Circle.hpp"
#include "Line.hpp"

/**
 * @brief 2 円の共通接線の列挙 (O(1))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/CommonTangents.hpp
 * @date 2026-12-21 01:34 (JST)
 * @commit 10b9962
 */
namespace geometry {
// 共通外接線、共通内接線の順に返す。円が一致して無数にある場合は空列。
inline std::vector<Line> common_tangents(Circle a, Circle b) {
    Real d = distance(a.center, b.center);
    if (d <= eps) return {};
    if (a.radius == 0 && b.radius == 0) return {Line(a.center, b.center)};

    Point u = (b.center - a.center) / d;
    std::vector<Line> lines;
    auto add = [&](Point normal) {
        Point p = a.center + normal * a.radius;
        // 2 接点が一致しても直線が定まるよう、法線から方向を作る。
        Real scale = std::max({Real(1), d, std::abs(p.x), std::abs(p.y)});
        lines.emplace_back(p, p + perpendicular(normal) * scale);
    };
    for (int s : {1, -1}) {
        // 半径 0 の円は点。内接線と外接線が重複する。
        if (s == -1 && (a.radius == 0 || b.radius == 0)) break;
        // 接線の単位法線 n は dot(n, u) = (ra - s * rb) / d を満たす。
        Real r = a.radius - s * b.radius;
        int cmp = sign(d - std::abs(r));
        if (cmp < 0) continue;
        if (cmp == 0) {
            add(u * (r < 0 ? -1 : 1));
            continue;
        }
        Point along = u * (r / d);
        Point offset = perpendicular(u) * (std::sqrt((d - r) * (d + r)) / d);
        add(along + offset);
        add(along - offset);
    }
    return lines;
}
} // namespace geometry
