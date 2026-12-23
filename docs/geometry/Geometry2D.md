---
title: "Geometry2D"
documentation_of: //src/geometry/Geometry2D.hpp
---

平面幾何の型と関数をまとめて読み込めます。`geometry` 名前空間で点、直線、線分、円、多角形、交点、$2$ 円の共通接線、凸包、直径、偏角ソート、三角形内の点の数え上げ、最小包含円を扱います。

座標型 `T` を `Point<T>`、`Line<T>`、`Segment<T>`、`Circle<T>`、`Polygon<T>` でそろえて使います。既定は `Integer`（`long long`）です。小数の座標には `Real`（`long double`）を指定します。

| 操作 | 整数入力での結果 |
| --- | --- |
| 偏角ソート、凸包、最遠点対、内外・交差判定 | 整数のまま処理 |
| `dot`、`cross`、`norm2`、`signed_area2`、`area2` | `__int128_t` |
| 距離、面積、直径 | `Real` |
| 射影、反射、回転、交点 | `Point<Real>` またはその列 |
| 共通接線、最小包含円 | `std::vector<Line<Real>>`、`Circle<Real>` |

`Point<Integer>` から `Point<Real>` に暗黙変換できます。逆方向の変換はできません。`sign(x)` は整数を厳密に比較し、実数には許容誤差 $10^{-12}$ を使います。

**制約**

- 座標の加減算・整数倍は `Integer` に、内積・外積やその和・積は `__int128_t` に収まること
- 円と直線・線分の交差判定や最小包含円では座標の $4$ 次の式まで計算します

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
    Polygon<Integer> h = convex_hull<Integer>({ {0, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}});
    assert(area2(h) == 8);
    assert(contains(h, Point<Integer>{1, 1}) == 1);
}
```
