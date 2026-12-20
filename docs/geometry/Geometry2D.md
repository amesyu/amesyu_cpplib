---
title: "Geometry2D"
documentation_of: //src/geometry/Geometry2D.hpp
---

平面幾何の型と関数をまとめて読み込めます。`geometry` 名前空間で点、直線、線分、円、多角形、交点、2 円の共通接線、凸包、直径、偏角ソート、三角形内の点の数え上げ、最小包含円を扱います。座標は `long double` で、`sign` の許容誤差は 1e-12 です。

## 使用例

```cpp
#include "src/geometry/Geometry2D.hpp"

int main() {
    using namespace geometry;
    Polygon h = convex_hull({ {0, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}});
    assert(area(h) == 4);
    assert(contains(h, Point{1, 1}) == 1);
}
```
