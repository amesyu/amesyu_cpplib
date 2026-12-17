---
title: "Heavy Light Decomposition (重軽分解)"
documentation_of: //src/tree/HeavyLightDecomposition.hpp
---

`path_query(u, v, vertex, f)` でパスを O(log n) 個の半開区間に分解し、各区間で `f(l, r)` を呼びます。頂点には `down[v]` の位置を割り当てます。辺を扱う場合は値を子側に置き `vertex=false` を指定します。

`path_noncommutative_query` では逆向きの区間は l > r で渡ります。構築時に隣接リストの順序が変わります。深い木では再帰スタックを十分に確保してください。

## 使用例

```cpp
#include "src/tree/HeavyLightDecomposition.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    HeavyLightDecomposition hld(g);
    int count = 0;
    hld.path_query(2, 3, true, [&](int l, int r) { count += r - l; });
    assert(count == 3);
}
```
