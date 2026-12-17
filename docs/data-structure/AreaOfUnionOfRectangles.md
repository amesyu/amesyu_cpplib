---
title: "Area of Union of Rectangles (長方形の和集合の面積, O(n log n))"
documentation_of: //src/data-structure/AreaOfUnionOfRectangles.hpp
---

`add(l, d, r, u)` で左下が `(l, d)`、右上が `(r, u)` の長方形を登録します。幅または高さが 0 のものは無視します。`run()` は重複部分を一度だけ数えた面積を返します。座標差と面積の両方が収まる型を選んでください。

x 方向に走査し、圧縮した y 座標の各区間に元の長さを持たせます。`MinCount` と遅延セグメント木で被覆数を管理し、最小値が 0 のときだけその長さを全長から引きます。長方形 n 個で時間 O(n log n)、空間 O(n) です。

`IntervalUnion<T>` 単体では、あらかじめ全端点を渡して構築し、`add_interval(l, r)` と `rem_interval(l, r)` で半開区間を更新します。`count_cover()` は被覆長を O(1) で返します。

## 使用例

```cpp
#include "src/data-structure/AreaOfUnionOfRectangles.hpp"

int main() {
    AreaOfUnionOfRectangles<long long> rects;
    rects.add(0, 0, 2, 2);
    rects.add(1, 1, 3, 3);
    assert(rects.run() == 7);
}
```
