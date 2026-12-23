---
title: "RotatingCalipers"
documentation_of: //src/geometry/RotatingCalipers.hpp
---

[ConvexHull](ConvexHull.hpp.html) の `convex_hull(p)` で凸包を求めてから渡します。

## rotating_calipers(H), convex_diameter(H)

```cpp
std::pair<int, int> rotating_calipers(const Polygon<T>& H)
Real convex_diameter(const Polygon<T>& H)
```

`rotating_calipers(H)` は凸包の最遠点対の添字、`convex_diameter(H)` はその距離を返します。`convex_diameter(H)` は空の凸包では $0$ を返します。

**制約**

- 凸包の頂点数は $0 \le H \le 10^8$
- 凸包の頂点を反時計回りに並べる
- 辺上の中間点と重複点を除く
- `rotating_calipers(H)` の入力は空でない

**計算量**

- 凸包の頂点数 $H$ に対して $\Theta(H)$ 時間、$\Theta(1)$ 追加空間

## 使用例

```cpp
#include "src/geometry/RotatingCalipers.hpp"

int main() {
    using namespace geometry;
    Polygon<Integer> h = convex_hull<Integer>({ {0, 0}, {3, 0}, {0, 4}});
    auto [i, j] = rotating_calipers(h);
    assert(distance(h[i], h[j]) == 5);
}
```
