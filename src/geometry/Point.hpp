#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Point
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Point.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace geometry {
using Integer = long long;
using Real = long double;
inline constexpr Real eps = 1e-12L;

// 積を取る前に広げる。整数の符号判定には eps を使わない。
template <class T>
using Wide = std::conditional_t<std::is_floating_point_v<T>, Real, __int128_t>;

template <class T>
inline int sign(T x) {
    if constexpr (std::is_floating_point_v<T>) return (x > eps) - (x < -eps);
    return (x > 0) - (x < 0);
}

template <class T = Integer>
struct Point {
    T x = 0, y = 0;

    Point() = default;
    Point(std::type_identity_t<T> x, std::type_identity_t<T> y) : x(x), y(y) {}

    template <class U>
        requires ((std::is_integral_v<U> || std::is_same_v<U, __int128_t>) && std::is_same_v<T, Real>)
    Point(Point<U> p) : x(p.x), y(p.y) {}

    friend Point operator+(Point a, Point b) { return {a.x + b.x, a.y + b.y}; }

    friend Point operator-(Point a, Point b) { return {a.x - b.x, a.y - b.y}; }

    Point operator*(T k) const { return {x * k, y * k}; }

    template <std::floating_point F>
        requires std::is_integral_v<T>
    Point<Real> operator*(F k) const { return Point<Real>(*this) * Real(k); }

    Point<Real> operator/(Real k) const {
        assert(k != 0);
        return {x / k, y / k};
    }

    bool operator==(const Point&) const = default;

    bool operator<(Point p) const { return std::tie(x, y) < std::tie(p.x, p.y); }
};

template <class X, class Y>
Point(X, Y) -> Point<std::conditional_t<std::is_integral_v<std::common_type_t<X, Y>>, Integer, Real>>;

template <class T>
inline Wide<T> dot(Point<T> a, Point<T> b) {
    return Wide<T>(a.x) * b.x + Wide<T>(a.y) * b.y;
}

template <class T>
inline Wide<T> cross(Point<T> a, Point<T> b) {
    return Wide<T>(a.x) * b.y - Wide<T>(a.y) * b.x;
}

template <class T>
inline Wide<T> cross(Point<T> a, Point<T> b, Point<T> c) {
    return cross(b - a, c - a);
}

template <class T>
inline Wide<T> norm2(Point<T> a) {
    return dot(a, a);
}

template <class T>
inline Real length(Point<T> a) {
    return std::hypot(Real(a.x), Real(a.y));
}

template <class T>
inline Real distance(Point<T> a, Point<T> b) {
    return length(a - b);
}

template <class T>
inline bool equal(Point<T> a, Point<T> b) {
    if constexpr (std::is_integral_v<T>) return a == b;
    return distance(a, b) <= eps;
}

template <class T>
inline Point<T> perpendicular(Point<T> a) {
    return {-a.y, a.x};
}

template <class T>
inline Point<Real> rotate(Point<T> a, Real rad) {
    return a * std::cos(rad) + perpendicular(a) * std::sin(rad);
}

// 反時計回り +1, 時計回り -1, 同一直線 0
template <class T>
inline int ccw(Point<T> a, Point<T> b, Point<T> c) {
    return sign(cross(a, b, c));
}
} // namespace geometry
