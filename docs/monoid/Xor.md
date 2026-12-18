---
title: "Xor (区間 XOR)"
documentation_of: //src/monoid/Xor.hpp
---

`monoid::Xor<T>` は区間 XORを求めるモノイドです。型 `T` の既定値は `long long` です。整数列のビットごとの排他的論理和を返します。単位元は 0 で、同じ値を 2 回 XOR すると打ち消し合います。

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
