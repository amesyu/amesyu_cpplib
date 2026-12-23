---
title: "Geometry3D"
documentation_of: //src/geometry/Geometry3D.hpp
---

`geometry::Point3D` で $3$ 次元の点とベクトルを表します。

## dot(a, b), cross(a, b)

```cpp
Real dot(Point3D a, Point3D b)
Point3D cross(Point3D a, Point3D b)
```

内積と外積をそれぞれ返します。

## norm2(a), length(a), distance(a, b)

```cpp
Real norm2(Point3D a)
Real length(Point3D a)
Real distance(Point3D a, Point3D b)
```

ベクトルの長さの二乗、長さ、$2$ 点間の距離をそれぞれ返します。

## signed_volume(a, b, c, d)

```cpp
Real signed_volume(Point3D a, Point3D b, Point3D c, Point3D d)
```

$4$ 点からなる四面体の符号付き体積を返します。

## Plane(a, b, c)

```cpp
Plane plane(Point3D a, Point3D b, Point3D c)
```

$3$ 点を通る平面を作ります。法線は `cross(b - a, c - a)` の向きです。

**制約**

- `Plane(a, b, c)` は `length(cross(b - a, c - a)) > eps` を満たす $3$ 点で構築する

## signed_distance(p), projection(p)

```cpp
Real plane.signed_distance(Point3D p)
Point3D plane.projection(Point3D p)
```

平面からの符号付き距離と平面上の垂線の足をそれぞれ返します。

## 使用例

```cpp
#include "src/geometry/Geometry3D.hpp"

int main() {
    using namespace geometry;
    Plane xy({0, 0, 0}, {1, 0, 0}, {0, 1, 0});
    Point3D p{1, 2, -3};
    assert(xy.signed_distance(p) == -3);
    assert((xy.projection(p) == Point3D{1, 2, 0}));
}
```
