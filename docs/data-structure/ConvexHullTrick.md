---
title: "Convex Hull Trick (傾きは広義単調減少, 最小値)"
documentation_of: //src/data-structure/ConvexHullTrick.hpp
---

傾きが広義単調減少になる順に `add_line(a, b)` で直線 y = ax + b を追加します。`query(x)` は最小値を O(log n) で返します。x が広義単調増加なら、不要な直線を捨てる `query_monotone(x)` で償却 O(1) になります。

## 使用例

```cpp
#include "src/data-structure/ConvexHullTrick.hpp"

int main() {
    ConvexHullTrick<> hull;
    hull.add_line(2, 1);
    hull.add_line(-1, 4);
    assert(hull.query(0) == 1);
    assert(hull.query_monotone(3) == 1);
}
```
