---
title: "MinCount (区間加算・最小値とその重みの総和)"
documentation_of: //src/monoid/MinCount.hpp
---

`MinCount<T, Count>::S` は最小値とその値を取る要素の重みの総和を持ちます。`{値}` と書くと重みは 1 です。`{値, 長さ}` とすると、最小値を取る区間の長さを合算できます。各要素の重みは正にしてください。

`op` は小さい側を採用し、同値なら重みを足します。`e()` は重み 0 の単位元です。`mapping` は最小値にだけ加算し、単位元は変えません。各演算は O(1) です。

`MinCount<T, Count>` は `monoid::LazyMonoid` を満たすため、通常版と永続版のどちらの遅延セグメント木にも渡せます。

## 使用例

```cpp
#include "src/monoid/MinCount.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

using M = MinCount<long long>;

int main() {
    std::vector<M::S> a{ {3}, {1}, {2}};
    lazy_segtree<M> seg(a);
    seg.apply(2, 3, -1);
    auto [mn, count] = seg.all_prod();
    assert(mn == 1 && count == 2);
}
```
