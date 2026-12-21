---
title: "Point"
documentation_of: //src/geometry/Point.hpp
---

`geometry::Point` は `long double` の座標を持つ点・ベクトルです。

## dot, cross

```cpp
Real dot(Point a, Point b)
Real cross(Point a, Point b)
Real cross(Point a, Point b, Point c)
```

`dot` は内積、`cross` は外積の符号付きの大きさを返します。3 引数の `cross` では $b-a$ と $c-a$ の外積を取ります。

## norm2, length, distance

```cpp
Real norm2(Point a)
Real length(Point a)
Real distance(Point a, Point b)
```

ベクトルの長さの二乗、長さ、2 点間の距離をそれぞれ返します。

## equal, ccw

```cpp
bool equal(Point a, Point b)
int ccw(Point a, Point b, Point c)
```

2 点の距離が `eps` 以下のとき `equal(a, b) = true` です。`ccw` は 3 点が反時計回りなら 1、時計回りなら -1、同一直線上なら 0 を返します。

## perpendicular, rotate

```cpp
Point perpendicular(Point a)
Point rotate(Point a, Real rad)
```

原点を中心に反時計回りに回転させた点を返します。回転角は `perpendicular` では 90 度、`rotate` では `rad` ラジアンです。

## 使用例

```cpp
#include "src/geometry/Point.hpp"

int main() {
    using namespace geometry;
    Point a{0, 0}, b{3, 0}, c{3, 4};
    assert(ccw(a, b, c) == 1);
    assert(distance(a, c) == 5);
}
```
