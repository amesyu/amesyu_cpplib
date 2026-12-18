---
title: "Gcd (区間の最大公約数)"
documentation_of: //src/monoid/Gcd.hpp
---

`monoid::Gcd<T>` は区間の最大公約数を求めるモノイドです。型 `T` の既定値は `long long` です。非負整数を対象に `std::gcd` で最大公約数を求めます。単位元は 0 で、0 だけの区間でも結果は 0 です。`bool` を除く整数型を指定します。

## 使用例

```cpp
#include "src/monoid/Gcd.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using M = monoid::Gcd<>;
    segtree<M> seg(std::vector<long long>{12, 18, 30, 9});
    assert(seg.prod(1, 4) == 3);
    assert(seg.prod(0, 3) == 6);
    assert(seg.prod(2, 2) == M::e());
}
```
