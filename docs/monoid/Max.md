---
title: "Max"
documentation_of: //src/monoid/Max.hpp
---

`monoid::Max<T>` は区間最大値を求めるモノイドです。型 `T` の既定値は `long long` です。

`M = monoid::Max<T>` とします。`M::op(a, b)` は大きい方を返します。`M::e()` が返す単位元は、整数型では型の最小値、負の無限大がある浮動小数点型では負の無限大です。負の値だけの配列にも使えます。

**計算量**

- `T` の演算とコピーが定数時間なら、`M::op(a, b)` と `M::e()` はどちらも $O(1)$ 時間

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
