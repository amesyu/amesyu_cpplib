#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief Circle
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Circle.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
struct Circle {
    Point center;
    Real radius;

    Circle(Point center, Real radius) : center(center), radius(radius) { assert(radius >= 0); }

    Real area() const { return std::numbers::pi_v<Real> * radius * radius; }

    // 内部 1, 円周上 0, 外部 -1
    int contains(Point p) const { return sign(radius - distance(center, p)); }
};
} // namespace geometry
