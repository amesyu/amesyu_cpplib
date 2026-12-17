---
title: "Graph Template"
documentation_of: //src/graph/GraphTemplate.hpp
---

`Graph(n)` で頂点番号 0 から n − 1 の隣接リストを作ります。`Tree` は `Graph` の別名です。`add_directed_edge` は片方向、`add_undirected_edge` は両方向に辺を追加します。`WeightedGraph<T>` では隣接リストの要素が `{行き先, 重み}` です。

## 使用例

```cpp
#include "src/graph/GraphTemplate.hpp"

int main() {
    WeightedGraph<int> g(3);
    g.add_undirected_edge(0, 2, 7);
    auto [v, cost] = g[2][0];
    assert(v == 0 && cost == 7);
}
```
