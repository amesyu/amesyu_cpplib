---
title: "Geometry3D"
documentation_of: //src/geometry/Geometry3D.hpp
---

`geometry::Point3D<T>` で $3$ 次元の点とベクトルを表します。`T` は `Integer`（既定）または `Real` です。整数入力の内積・外積・体積の $6$ 倍には `Wide<Integer>`（`__int128_t`）を使います。座標差は `Integer` に、積や和などの途中結果は `Wide<Integer>` に収まる必要があります。

## dot(a, b), cross(a, b)

```cpp
Wide<T> dot(Point3D<T> a, Point3D<T> b)
Point3D<Wide<T>> cross(Point3D<T> a, Point3D<T> b)
```

内積と外積をそれぞれ返します。

## norm2(a), length(a), distance(a, b)

```cpp
Wide<T> norm2(Point3D<T> a)
Real length(Point3D<T> a)
Real distance(Point3D<T> a, Point3D<T> b)
```

ベクトルの長さの二乗、長さ、$2$ 点間の距離をそれぞれ返します。

## signed_volume6(a, b, c, d), signed_volume(a, b, c, d)

```cpp
Wide<T> signed_volume6(Point3D<T> a, Point3D<T> b, Point3D<T> c, Point3D<T> d)
Real signed_volume(Point3D<T> a, Point3D<T> b, Point3D<T> c, Point3D<T> d)
```

$4$ 点からなる四面体の符号付き体積の $6$ 倍と、符号付き体積をそれぞれ返します。

## Plane(a, b, c)

```cpp
Plane<T> plane(Point3D<T> a, Point3D<T> b, Point3D<T> c)
```

$3$ 点を通る平面を作ります。整数入力の法線 `normal` は `cross(b - a, c - a)`、実数入力ではこれを正規化したベクトルです。

**制約**

- `Plane(a, b, c)` は `length(cross(b - a, c - a)) > eps` を満たす $3$ 点で構築する

## signed_distance(p), projection(p)

```cpp
Real plane.signed_distance(Point3D<T> p)
Point3D<Real> plane.projection(Point3D<T> p)
```

平面からの符号付き距離と平面上の垂線の足をそれぞれ返します。

## 使用例

```cpp
#include "src/geometry/Geometry3D.hpp"

int main() {
    using namespace geometry;
    Plane<Integer> xy({0, 0, 0}, {1, 0, 0}, {0, 1, 0});
    Point3D<Integer> p{1, 2, -3};
    assert(xy.signed_distance(p) == -3);
    assert((xy.projection(p) == Point3D<Real>{1, 2, 0}));
}
```
