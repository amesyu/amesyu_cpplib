#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief Geometry3D
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Geometry3D.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace geometry {
template <class T = Integer>
struct Point3D {
    T x = 0, y = 0, z = 0;

    Point3D() = default;
    Point3D(std::type_identity_t<T> x, std::type_identity_t<T> y, std::type_identity_t<T> z) : x(x), y(y), z(z) {}

    template <class U>
        requires ((std::is_integral_v<U> || std::is_same_v<U, __int128_t>) && std::is_same_v<T, Real>)
    Point3D(Point3D<U> p) : x(p.x), y(p.y), z(p.z) {}

    friend Point3D operator+(Point3D a, Point3D b) {
        return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    friend Point3D operator-(Point3D a, Point3D b) {
        return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Point3D operator*(T k) const { return {x * k, y * k, z * k}; }

    template <std::floating_point F>
        requires (!std::is_floating_point_v<T>)
    Point3D<Real> operator*(F k) const { return Point3D<Real>(*this) * Real(k); }

    Point3D<Real> operator/(Real k) const {
        assert(k != 0);
        return {x / k, y / k, z / k};
    }

    bool operator==(const Point3D&) const = default;
};

template <class X, class Y, class Z>
Point3D(X, Y, Z) -> Point3D<std::conditional_t<std::is_integral_v<std::common_type_t<X, Y, Z>>, Integer, Real>>;

template <class T, class U = T>
inline auto dot(Point3D<T> a, Point3D<U> b) {
    using W = Wide<std::common_type_t<T, U>>;
    return W(a.x) * b.x + W(a.y) * b.y + W(a.z) * b.z;
}

template <class T>
inline Point3D<Wide<T>> cross(Point3D<T> a, Point3D<T> b) {
    using W = Wide<T>;
    return {W(a.y) * b.z - W(a.z) * b.y, W(a.z) * b.x - W(a.x) * b.z,
            W(a.x) * b.y - W(a.y) * b.x};
}

template <class T>
inline Wide<T> norm2(Point3D<T> a) {
    return dot(a, a);
}

template <class T>
inline Real length(Point3D<T> a) {
    return std::hypot(Real(a.x), Real(a.y), Real(a.z));
}

template <class T>
inline Real distance(Point3D<T> a, Point3D<T> b) {
    return length(a - b);
}

template <class T>
inline Wide<T> signed_volume6(Point3D<T> a, Point3D<T> b, Point3D<T> c, Point3D<T> d) {
    return dot(cross(b - a, c - a), d - a);
}

template <class T>
inline Real signed_volume(Point3D<T> a, Point3D<T> b, Point3D<T> c, Point3D<T> d) {
    return Real(signed_volume6(a, b, c, d)) / 6;
}

template <class T = Integer>
struct Plane {
    Point3D<T> point;
    Point3D<Wide<T>> normal;

    Plane(Point3D<T> a, Point3D<T> b, Point3D<T> c) : point(a), normal(cross(b - a, c - a)) {
        if constexpr (std::is_integral_v<T>) {
            assert(normal != Point3D<Wide<T>>{});
        } else {
            assert(length(normal) > eps);
            normal = normal / length(normal);
        }
    }

    Real signed_distance(Point3D<T> p) const {
        return dot(normal, p - point) / length(normal);
    }

    Point3D<Real> projection(Point3D<T> p) const {
        return p - normal * (Real(dot(normal, p - point)) / norm2(normal));
    }
};
} // namespace geometry
