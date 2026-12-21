---
title: "MinimumEnclosingCircle"
documentation_of: //src/geometry/MinimumEnclosingCircle.hpp
---

## minimum_enclosing_circle

```cpp
Circle minimum_enclosing_circle(const std::vector<Point>& points)
```

`minimum_enclosing_circle(p)` は点列 `p` の全点を内部または円周上に含む最小の `Circle` を返します。空なら原点を中心とする半径 0 の円を返します。重複点や一直線上の点も扱えます。

入力のコピーをランダムに並べ替え、円の外に点が現れるたびにその点を円周上に固定して円を作り直します。浮動小数点演算の丸めにより、実行ごとに結果がわずかに変わることがあります。

**制約**

- 点数は $0 \le N \le 10^8$
- 空の点列や重複点を許す

**計算量**

- 点数を $N$ として $\Theta(N^3)$ 時間
- expected $\Theta(N)$ 時間
- $\Theta(N)$ 追加空間

## 使用例

```cpp
#include "src/geometry/MinimumEnclosingCircle.hpp"

int main() {
    using namespace geometry;
    Circle c = minimum_enclosing_circle({ {0, 0}, {4, 0}, {2, 4} });
    assert(equal(c.center, {2, 1.5L}));
    assert(std::abs(c.radius - 2.5L) < eps);
}
```
