---
title: "Dynamic Segment Tree (AVL 木, 一点更新・区間積 O(log N), 空間 O(N))"
documentation_of: //src/segment-tree/DynamicSegmentTree.hpp
---

`dynamic_segtree<M, Index>` は `[0, n)` または `[l, r)` を指定して構築します。座標型 `Index` の既定値は `long long` です。`set(p, x)` で上書きし、`prod(l, r)` は座標順に積を取ります。未設定の座標は `M::e()` です。

AVL 木に更新済みの座標のみを保持します。異なる更新座標数を N として空間 O(N)、`set`・`get`・`prod`・`max_right`・`min_left` は各 O(log(N + 1))、`all_prod` は O(1) です。境界探索の述語は単位元で真、区間を伸ばすと単調に偽になるものを指定します。

## 使用例

```cpp
#include "src/segment-tree/DynamicSegmentTree.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    dynamic_segtree<Sum> seg(1LL << 60);
    seg.set(3, 5);
    seg.set(1LL << 50, 8);
    assert(seg.prod(0, 1LL << 50) == 5);
    assert(seg.all_prod() == 13 && seg.node_count() == 2);
}
```
