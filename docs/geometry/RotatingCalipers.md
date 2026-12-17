---
title: "回転キャリパー法 (凸多角形の直径, O(n))"
documentation_of: //src/geometry/RotatingCalipers.hpp
---

`convex_hull(p)` で辺上の中間点を除いてから渡します。`rotating_calipers(h)` は空でない凸包 h の最遠点対の添字を返します。`convex_diameter(h)` はその距離を返し、空なら 0 です。凸包の頂点数に対して線形時間です。

## 使用例

```cpp
#include "src/geometry/RotatingCalipers.hpp"

int main() {
    using namespace geometry;
    Polygon h = convex_hull({ {0, 0}, {3, 0}, {0, 4}});
    auto [i, j] = rotating_calipers(h);
    assert(distance(h[i], h[j]) == 5);
}
```
