---
title: "GraphTemplate"
documentation_of: //src/graph/GraphTemplate.hpp
---

`Graph` は重みなし、`WeightedGraph<T>` は重み付きグラフを表します。`Tree` は `Graph` の別名です。

## コンストラクタ

```cpp
Graph g(int N)
WeightedGraph<T> wg(int N)
```

頂点数 $N$ の隣接リストを作ります。頂点番号は 0-indexed です。`wg[u]` の要素は `{行き先, 重み}` です。

**制約**

- $0 \le N \le 10^8$

## add_directed_edge(u, v), add_undirected_edge(u, v), add_directed_edge(u, v, w), add_undirected_edge(u, v, w)

```cpp
void g.add_directed_edge(int u, int v)
void g.add_undirected_edge(int u, int v)
void wg.add_directed_edge(int u, int v, T w)
void wg.add_undirected_edge(int u, int v, T w)
```

`add_directed_edge(u, v)` は $u$ から $v$ への辺を、`add_undirected_edge(u, v)` は両方向の辺を追加します。重み付きグラフでは第 $3$ 引数に重み `w` を渡します。

**制約**

- $0 \le u,v < N$
- 追加後の辺数は $10^8$ 以下
- 自己ループと多重辺を許す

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
