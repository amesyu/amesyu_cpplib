---
title: "Gcd"
documentation_of: //src/monoid/Gcd.hpp
---

`monoid::Gcd<T>` は区間の最大公約数を求めるモノイドです。型 `T` の既定値は `long long` です。

`M = monoid::Gcd<T>` とします。`M::op(a, b)` は非負整数 $a,b$ の最大公約数を `std::gcd(a, b)` で求めます。`M::e()` は $0$ を返します。$0$ だけの区間でも結果は $0$ です。

**制約**

- `T` は `bool` 以外の整数型
- 要素は非負

**計算量**

- 入力値の上限を $V$ として `M::op(a, b)` は $O(\log V)$ 時間
- `M::e()` は $O(1)$ 時間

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
