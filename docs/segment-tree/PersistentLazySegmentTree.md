---
title: "永続遅延セグメント木 (set / apply は新しい版を返す)"
documentation_of: //src/segment-tree/PersistentLazySegmentTree.hpp
---

`apply(l, r, f)` と `set(p, x)` は更新後の版を返します。`composition(f, g)` は g の後に f を適用します。クエリでは祖先の作用を引数で渡すため、古い版を変更しません。更新・区間積は O(log n)、更新ごとの追加空間は O(log n) です。

## 使用例

```cpp
#include "src/segment-tree/PersistentLazySegmentTree.hpp"
#include "src/monoid/MinCount.hpp"

using M = MinCount<long long>;

int main() {
    using Tree = persistent_lazy_segtree<M::S, M::op, M::e, M::F,
                                         M::mapping, M::composition, M::id>;
    Tree a(std::vector<M::S>{ {3}, {1}, {2}});
    auto b = a.apply(0, 2, 5);
    assert(a.all_prod().min == 1 && b.all_prod().min == 2);
}
```
