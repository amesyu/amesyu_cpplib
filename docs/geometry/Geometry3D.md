---
title: "3 次元の点・ベクトル・平面"
documentation_of: //src/geometry/Geometry3D.hpp
---

`Point3D` で 3 次元の点とベクトルを表します。`Plane(a, b, c)` には同一直線上にない 3 点を渡します。法線は `cross(b - a, c - a)` の向きです。`signed_distance` は平面からの符号付き距離、`projection` は平面上の垂線の足を返します。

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
