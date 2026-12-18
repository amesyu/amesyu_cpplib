---
title: "Lazy Segment Tree"
documentation_of: //src/segment-tree/LazySegmentTree.hpp
---

`lazy_segtree<M>` に `monoid::LazyMonoid` を満たす型を渡します。区間積の型 `S`、演算 `op`、単位元 `e()` に加え、作用の型 `F`、`mapping(f, x)`、`composition(f, g)`、恒等写像 `id()` を同じ型に定義します。`composition(f, g)` は g の後に f を適用します。作用は区間積と両立する必要があります。

`apply(l, r, f)` は `[l, r)` に作用させます。更新・区間積・境界探索は O(log n)、`all_prod()` と `prod(0, n)` は O(1) です。例では区間加算後の最小値とその個数を取得します。

[区間和とアフィン変換](../monoid/RangeSum.hpp.html) や [区間の最小値・最大値と chmin、chmax](../monoid/RangeMinMax.hpp.html) にも定義済みの型があります。

## 使用例

```cpp
#include "src/segment-tree/LazySegmentTree.hpp"
#include "src/monoid/MinCount.hpp"

using M = MinCount<long long>;

int main() {
    std::vector<M::S> a{ {3}, {1}, {2}};
    lazy_segtree<M> seg(a);
    seg.apply(2, 3, -1);
    auto [mn, count] = seg.all_prod();
    assert(mn == 1 && count == 2);
}
```
