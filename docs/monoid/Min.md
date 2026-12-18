---
title: "Min (区間最小値)"
documentation_of: //src/monoid/Min.hpp
---

`monoid::Min<T>` は区間最小値を求めるモノイドです。型 `T` の既定値は `long long` です。空区間の単位元は整数型では型の最大値、正の無限大がある浮動小数点型では正の無限大です。

## 使用例

```cpp
#include "src/monoid/Min.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using M = monoid::Min<>;
    segtree<M> seg(std::vector<long long>{2, 3, 5, 7});
    assert(seg.prod(1, 4) == 3);
    assert(seg.prod(0, 3) == 2);
    assert(seg.prod(2, 2) == M::e());
}
```
