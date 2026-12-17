---
title: "補助木 (指定頂点と LCA からなる仮想木, 構築 O(k log k))"
documentation_of: //src/tree/AuxiliaryTree.hpp
---

`build(vertices)` は指定頂点と必要な最小共通祖先を含む補助木を作ります。`vertices[i]` は元の頂点番号、`parent[i]` は補助木での親の添字、`distance[i]` は親までの辺数です。根の親は -1 です。指定頂点数 k に対し構築は O(k log k) です。

## 使用例

```cpp
#include "src/tree/AuxiliaryTree.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    AuxiliaryTree aux(g);
    auto t = aux.build({2, 3});
    assert(t.vertices.size() == 3 && t.vertices[0] == 1);
}
```
