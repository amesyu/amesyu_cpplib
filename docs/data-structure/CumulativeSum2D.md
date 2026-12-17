---
title: "二次元累積和 ([x1,x2) × [y1,y2))"
documentation_of: //src/data-structure/CumulativeSum2D.hpp
---

長方形の配列を O(HW) で前計算します。`prod(x1, y1, x2, y2)` は行 `[x1, x2)`、列 `[y1, y2)` の矩形和を O(1) で返します。

## 使用例

```cpp
#include "src/data-structure/CumulativeSum2D.hpp"

int main() {
    std::vector<std::vector<int>> a = { {1, 2}, {3, 4}};
    CumulativeSum2D<> s(a);
    assert(s.prod(0, 1, 2, 2) == 6);
}
```
