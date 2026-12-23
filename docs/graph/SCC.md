---
title: "SCC"
documentation_of: //src/graph/SCC.hpp
---

## StronglyConnectedComponents(g, comp, order)

```cpp
int StronglyConnectedComponents(const Graph& g, std::vector<int>& comp, std::vector<int>& order)
```

頂点数 $V$、辺数 $E$ の有向グラフを強連結成分分解します。戻り値は成分数、`comp[v]` は頂点 $v$ が属する成分番号です。成分番号はトポロジカル順に 0-indexed で付けます。`order` は最初の DFS の帰りがけ順を逆に並べた列です。

**制約**

- 頂点数は $0 \le V \le 10^8$
- 辺数は $0 \le E \le 10^8$
- 各辺の両端は $0 \le u,v < V$
- `comp` と `order` には異なる配列を渡す

**計算量**

- 時間・追加空間ともに $\Theta(V+E)$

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
