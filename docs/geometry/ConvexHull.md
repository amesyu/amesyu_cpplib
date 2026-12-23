---
title: "ConvexHull"
documentation_of: //src/geometry/ConvexHull.hpp
---

## convex_hull(p, keep_collinear), graham_scan(p)

```cpp
Polygon<T> convex_hull(Polygon<T> p, bool keep_collinear = false)
Polygon<T> graham_scan(Polygon<T> p)
```

`convex_hull(p)` は重複と辺上の中間点を除いた凸包の頂点を反時計回りに返します。`keep_collinear = true` を指定すると辺上の点も残します。`graham_scan(p)` でも凸包を求められます。

**制約**

- 点数は $0 \le N \le 10^8$
- 空の点列や重複点を許す

**計算量**

- 点数を $N$ として、`convex_hull(p, keep_collinear)` と `graham_scan(p)` はともに $\Theta(N \log N)$ 時間、$\Theta(N)$ 空間

## 使用例

```cpp
#include "src/geometry/ConvexHull.hpp"

int main() {
    using namespace geometry;
    Polygon<Integer> p{ {0, 0}, {1, 0}, {2, 0}, {0, 1}};
    assert(convex_hull(p).size() == 3);
    assert(convex_hull(p, true).size() == 4);
}
```
