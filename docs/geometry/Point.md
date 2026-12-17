---
title: "2 次元の点・ベクトル"
documentation_of: //src/geometry/Point.hpp
---

`geometry::Point` は `long double` の座標を持つ点・ベクトルです。`dot` は内積、`cross` は外積の符号付きの大きさを返します。`ccw(a, b, c)` は反時計回りなら 1、時計回りなら -1、同一直線なら 0 です。近似比較には `equal` を使います。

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
