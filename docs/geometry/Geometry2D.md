---
title: "Geometry2D"
documentation_of: //src/geometry/Geometry2D.hpp
---

平面幾何の型と関数をまとめて読み込めます。`geometry` 名前空間で点、直線、線分、円、多角形、交点、$2$ 円の共通接線、凸包、直径、偏角ソート、三角形内の点の数え上げ、最小包含円を扱います。座標は `long double` で、`sign(x)` の許容誤差は $10^{-12}$ です。

**計算量**

- 点数または頂点数を $N$ とする
- 多角形の面積・内外判定・凸性判定と凸多角形の直径は $\Theta(N)$ 時間
- 偏角ソートと凸包は $\Theta(N\log N)$ 時間
- 最小包含円は最悪 $O(N^3)$ 時間、expected $\Theta(N)$ 時間
- 三角形内の点の数え上げは [CountPointsInTriangles](CountPointsInTriangles.hpp.html) の前計算後に $1$ クエリ $\Theta(1)$ 時間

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
