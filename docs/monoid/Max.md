---
title: "Max (区間最大値)"
documentation_of: //src/monoid/Max.hpp
---

`monoid::Max<T>` は区間最大値を求めるモノイドです。型 `T` の既定値は `long long` です。空区間の単位元は整数型では型の最小値、負の無限大がある浮動小数点型では負の無限大です。負の値だけの配列にも使えます。

## 使用例

```cpp
#include "src/monoid/Max.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using M = monoid::Max<>;
    segtree<M> seg(std::vector<long long>{-2, -3, -5, -7});
    assert(seg.prod(1, 4) == -3);
    assert(seg.prod(0, 3) == -2);
    assert(seg.prod(2, 2) == M::e());
}
```
