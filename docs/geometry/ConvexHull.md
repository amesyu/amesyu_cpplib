---
title: "凸包 (反時計回り, O(n log n))"
documentation_of: //src/geometry/ConvexHull.hpp
---

`convex_hull(p)` は重複と辺上の中間点を除いた凸包の頂点を反時計回りに返します。第 2 引数を真にすると辺上の点も残します。`graham_scan(p)` でも凸包を求められます。どちらも O(n log n) です。

## 使用例

```cpp
#include "src/geometry/ConvexHull.hpp"

int main() {
    using namespace geometry;
    Polygon p{ {0, 0}, {1, 0}, {2, 0}, {0, 1}};
    assert(convex_hull(p).size() == 3);
    assert(convex_hull(p, true).size() == 4);
}
```
