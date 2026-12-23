---
title: "MinCostFlow"
documentation_of: //src/flow/MinCostFlow.hpp
---

最小費用流を求めます。`MinCostFlow<Cap, Cost>` は `mcf_graph<Cap, Cost>` の別名です。頂点数を $V$、辺数を $E$ とすると、グラフの空間は $\Theta(V+E)$ です。

## コンストラクタ

```cpp
mcf_graph<Cap, Cost> g(int V)
```

頂点数 $V$、辺数 $0$ の有向グラフを作ります。

**制約**

- $0 \le V \le 10^8$

**計算量**

- $\Theta(V)$ 時間

## add_edge(u, v, cap, cost)

```cpp
int g.add_edge(int u, int v, Cap cap, Cost cost)
```

頂点 $u$ から $v$ に容量 `cap`、単価 `cost` の辺を追加し、0-indexed の辺番号を返します。

**制約**

- $0 \le u,v < V$
- 追加後の辺数は $1 \le E \le 10^8$
- $0 \le \mathrm{cap}$
- $0 \le \mathrm{cost}$

**計算量**

- amortized $\Theta(1)$ 時間

## flow(s, t), flow(s, t, limit), slope(s, t), slope(s, t, limit)

```cpp
std::pair<Cap, Cost> g.flow(int s, int t)
std::pair<Cap, Cost> g.flow(int s, int t, Cap limit)
std::vector<std::pair<Cap, Cost>> g.slope(int s, int t)
std::vector<std::pair<Cap, Cost>> g.slope(int s, int t, Cap limit)
```

`flow(s, t, limit)` は `limit` を上限に $s$ から $t$ へ流せる最大流量とその最小費用の組を返します。`slope(s, t, limit)` は流量と最小費用の折れ線の頂点列を $(0,0)$ から順に返します。上限は省略できます。

**制約**

- $0 \le s,t < V$
- $s \ne t$
- 上限を指定する場合は $0 \le \mathrm{limit}$
- 追加流量が `Cap` に収まる
- 経路費用・ポテンシャル・総費用が `Cost` に収まる
- 同一インスタンスで `flow(s, t, limit)` と `slope(s, t, limit)` を呼べるのは合わせて $1$ 回まで

**計算量**

- 流量を増やした回数を $K$ として $O(K(V+E\log E))$ 時間（整数容量の場合、$K$ は流量以下）

## get_edge(i), edges()

```cpp
edge g.get_edge(int i)
std::vector<edge> g.edges()
```

`get_edge(i)` は辺番号 $i$ の情報を、`edges()` は全辺の情報を追加順に返します。容量と現在の流量を参照できます。

**制約**

- `get_edge(i)` では $0 \le i < E$

**計算量**

- `get_edge(i)` は $\Theta(1)$ 時間、`edges()` は $\Theta(E)$ 時間

## 使用例

```cpp
#include "src/flow/MinCostFlow.hpp"

int main() {
    mcf_graph<int, long long> g(2);
    g.add_edge(0, 1, 2, 3);
    g.add_edge(0, 1, 4, 5);
    auto [flow, cost] = g.flow(0, 1, 3);
    assert(flow == 3 && cost == 11);
}
```

## 参考

- [AtCoder Library の mincostflow.hpp](https://github.com/atcoder/ac-library/blob/master/atcoder/mincostflow.hpp)（CC0 1.0）を一部改変して使用しています。
