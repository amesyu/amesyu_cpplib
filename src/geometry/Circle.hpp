#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief Circle
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Circle.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
template <class T = Integer>
struct Circle {
    Point<T> center;
    T radius;

    Circle(Point<T> center, std::type_identity_t<T> radius) : center(center), radius(radius) {
        assert(radius >= 0);
    }

    Real area() const { return std::numbers::pi_v<Real> * radius * radius; }

    // 内部 1, 円周上 0, 外部 -1
    int contains(Point<T> p) const {
        if constexpr (std::is_integral_v<T>)
            return sign(Wide<T>(radius) * radius - norm2(center - p));
        return sign(radius - distance(center, p));
    }
};

template <std::floating_point F>
Circle(Point<Real>, F) -> Circle<Real>;

namespace detail {
// 中心間距離と |r| の比較。r は半径の和または差。
template <class T>
inline int compare_radii(Circle<T> a, Circle<T> b, Wide<T> r) {
    if constexpr (std::is_integral_v<T>)
        return sign(norm2(b.center - a.center) - r * r);
    return sign(distance(a.center, b.center) - std::abs(Real(r)));
}
} // namespace detail
} // namespace geometry
