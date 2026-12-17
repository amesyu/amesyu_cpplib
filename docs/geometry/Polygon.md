---
title: "多角形 (符号付き面積・内外判定・凸性)"
documentation_of: //src/geometry/Polygon.hpp
---

頂点を辺に沿った順で並べます。始点の重複は不要です。`signed_area` は反時計回りで正、`area` はその絶対値です。`contains(p, q)` は内部 1、境界 0、外部 -1 を返します。各操作は頂点数に比例します。

## 使用例

```cpp
#include "src/geometry/Polygon.hpp"

int main() {
    using namespace geometry;
    Polygon p{ {0, 0}, {4, 0}, {0, 3}};
    assert(area(p) == 6 && contains(p, Point{1, 1}) == 1);
}
```
