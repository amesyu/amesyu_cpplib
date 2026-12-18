#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Point.hpp"

/**
 * @brief 3 次元の点・ベクトル・平面
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/Geometry3D.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace geometry {
struct Point3D {
    Real x = 0, y = 0, z = 0;

    Point3D operator+(Point3D p) const { return {x + p.x, y + p.y, z + p.z}; }

    Point3D operator-(Point3D p) const { return {x - p.x, y - p.y, z - p.z}; }

    Point3D operator*(Real k) const { return {x * k, y * k, z * k}; }

    Point3D operator/(Real k) const {
        assert(k != 0);
        return {x / k, y / k, z / k};
    }

    bool operator==(const Point3D&) const = default;
};

inline Real dot(Point3D a, Point3D b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Point3D cross(Point3D a, Point3D b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

inline Real norm2(Point3D a) {
    return dot(a, a);
}

inline Real length(Point3D a) {
    return std::sqrt(norm2(a));
}

inline Real distance(Point3D a, Point3D b) {
    return length(a - b);
}

inline Real signed_volume(Point3D a, Point3D b, Point3D c, Point3D d) {
    return dot(cross(b - a, c - a), d - a) / 6;
}

struct Plane {
    Point3D point, normal;

    Plane(Point3D a, Point3D b, Point3D c) : point(a), normal(cross(b - a, c - a)) {
        assert(length(normal) > eps);
        normal = normal / length(normal);
    }

    Real signed_distance(Point3D p) const { return dot(p - point, normal); }

    Point3D projection(Point3D p) const { return p - normal * signed_distance(p); }
};
} // namespace geometry
