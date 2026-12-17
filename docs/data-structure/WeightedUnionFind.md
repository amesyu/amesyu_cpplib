---
title: "重み付き Union Find (ポテンシャル付き, 償却 O(α(n)))"
documentation_of: //src/data-structure/WeightedUnionFind.hpp
---

`merge(x, y, w)` は `potential(y) - potential(x) = w` を課し、成功時に代表元、矛盾時に `-1` を返します。`unite` は新しく連結したときのみ `true` です。`diff(x, y)` は `same(x, y)` が真のときに呼びます。連結と差の取得は償却 O(α(n)) です。

非可換群には `WeightedUnionFind<T, op, e, inv>` を使います。`diff(x, y)` は `op(inv(potential(x)), potential(y))` です。

## 使用例

```cpp
#include "src/data-structure/WeightedUnionFind.hpp"

int main() {
    WeightedUnionFind<> uf(3);
    uf.merge(0, 1, 5);
    uf.merge(1, 2, -2);
    assert(uf.diff(0, 2) == 3);
    assert(uf.merge(0, 2, 4) == -1);
}
```
