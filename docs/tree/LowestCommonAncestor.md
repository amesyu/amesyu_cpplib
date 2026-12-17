---
title: "Lowest Common Ancestor (Euler Tour + Disjoint Sparse Table)"
documentation_of: //src/tree/LowestCommonAncestor.hpp
---

根付き木で `get(u, v)` は最小共通祖先、`dist(u, v)` はパスの辺数を返します。根は第 2 引数で指定でき、既定は 0 です。構築は O(n log n)、取得は O(1) です。

## 使用例

```cpp
#include "src/tree/LowestCommonAncestor.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    LowestCommonAncestor lca(g);
    assert(lca.get(2, 3) == 1 && lca.dist(2, 3) == 2);
}
```
