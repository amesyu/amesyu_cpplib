---
title: "Segment Tree"
documentation_of: //src/segment-tree/SegmentTree.hpp
---

`segtree<M>` に値の型 `M::S`、結合的な演算 `M::op(a, b)`、単位元を返す `M::e()` を持つ型を渡します。`monoid::Monoid<M>` をコンパイル時に検査します。`set(p, x)` と `prod(l, r)` は O(log n)、`get(p)` と `all_prod()` と `prod(0, n)` は O(1) です。積は `[l, r)` の左から右に取ります。

`max_right(l, g)` は積が条件を満たす最大の右端、`min_left(r, g)` は最小の左端を探します。`g(M::e())` は真で、区間を伸ばすと単調に偽になることが必要です。

区間和なら [monoid::Sum](../monoid/Sum.hpp.html) を使えます。下の例は同じ演算を自分で定義する場合です。

## 使用例

```cpp
#include "src/segment-tree/SegmentTree.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    segtree<Sum> seg(std::vector<long long>{1, 2, 4});
    seg.set(1, 3);
    assert(seg.prod(1, 3) == 7);
    assert(seg.max_right(0, [](long long s) { return s <= 4; }) == 2);
}
```
