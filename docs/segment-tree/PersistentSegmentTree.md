---
title: "永続セグメント木 (一点更新・区間積, set は新しい版を返す)"
documentation_of: //src/segment-tree/PersistentSegmentTree.hpp
---

古い版を残して `set(p, x)` で新しい版を作ります。`prod(l, r)` はその版の `[l, r)` の積です。長さだけを指定するとすべて単位元で始まり、更新した経路だけノードを作ります。更新・区間積は O(log n) です。

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/PersistentSegmentTree.hpp"

int main() {
    persistent_segtree<monoid::Sum<>> a(8);
    auto b = a.set(3, 7);
    auto c = b.set(1, 2);
    assert(b.all_prod() == 7 && c.prod(1, 4) == 9);
}
```
