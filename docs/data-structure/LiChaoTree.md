---
title: "Li Chao Tree (座標先読み, 直線・線分追加, 最小値)"
documentation_of: //src/data-structure/LiChaoTree.hpp
---

クエリで使う全 x 座標を渡して構築します。`add_line(a, b)` は直線 y = ax + b を全域に、`add_segment(l, r, a, b)` は `[l, r)` だけに追加します。`query(x)` は最小値を返し、候補がなければ型の最大値を返します。座標数 n に対し直線追加・取得は O(log n)、線分追加は O(log² n) です。

## 使用例

```cpp
#include "src/data-structure/LiChaoTree.hpp"

int main() {
    LiChaoTree<> t({-1, 0, 5});
    t.add_line(2, 1);
    t.add_segment(0, 5, 0, -4);
    assert(t.query(0) == -4 && t.query(5) == 11);
}
```
