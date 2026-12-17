---
title: "Strongly Connected Components (Kosaraju)"
documentation_of: //src/graph/SCC.hpp
---

有向グラフを O(V + E) で強連結成分分解します。戻り値は成分数、`comp[v]` は頂点 v が属する成分番号です。成分番号は 0 始まりのトポロジカル順です。`order` は最初の DFS の帰りがけ順を逆に並べた列です。

## 使用例

```cpp
#include "src/graph/SCC.hpp"

int main() {
    Graph g(3);
    g.add_undirected_edge(0, 1);
    g.add_directed_edge(1, 2);
    std::vector<int> comp, order;
    int n = StronglyConnectedComponents(g, comp, order);
    assert(n == 2 && comp[0] == comp[1] && comp[1] < comp[2]);
}
```
