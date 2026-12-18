#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief 円
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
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
