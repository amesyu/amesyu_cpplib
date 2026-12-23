---
title: "Xor"
documentation_of: //src/monoid/Xor.hpp
---

`monoid::Xor<T>` は区間 XOR を求めるモノイドです。型 `T` の既定値は `long long` です。

`M = monoid::Xor<T>` とします。`M::op(a, b)` は整数 $a,b$ のビットごとの排他的論理和を、`M::e()` は $0$ を返します。同じ値を $2$ 回 XOR すると打ち消し合います。

**計算量**

- `T` の演算とコピーが定数時間なら、`M::op(a, b)` と `M::e()` はどちらも $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Xor.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using M = monoid::Xor<>;
    segtree<M> seg(std::vector<long long>{2, 3, 5, 7});
    assert(seg.prod(1, 4) == 1);
    assert(seg.prod(0, 3) == 4);
    assert(seg.prod(2, 2) == M::e());
}
```
