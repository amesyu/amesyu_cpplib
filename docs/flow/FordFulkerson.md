---
title: "FordFulkerson"
documentation_of: //src/flow/FordFulkerson.hpp
---

整数容量のグラフの最大流を求めます。頂点数を $V$、辺数を $E$ とすると、グラフの空間は $\Theta(V+E)$ です。

## コンストラクタ

```cpp
FordFulkerson<Cap> g(int V)
```

頂点数 $V$、辺数 $0$ の有向グラフを作ります。

**制約**

- $0 \le V \le 10^8$
- 容量は整数

**計算量**

- $\Theta(V)$ 時間

## add_edge(u, v, cap)

```cpp
int g.add_edge(int u, int v, Cap cap)
```

頂点 $u$ から $v$ に容量 `cap` の辺を追加し、0-indexed の辺番号を返します。

**制約**

- $0 \le u,v < V$
- 追加後の辺数は $1 \le E \le 10^8$
- $0 \le \mathrm{cap}$

**計算量**

- amortized $\Theta(1)$ 時間

## flow(s, t), flow(s, t, limit)

```cpp
Cap g.flow(int s, int t)
Cap g.flow(int s, int t, Cap limit)
```

現在の流れに加えて $s$ から $t$ へ流した流量を返します。`limit` を指定すると、追加流量をその値以下に抑えます。

**制約**

- $0 \le s,t < V$
- $s \ne t$
- 上限を指定する場合は $0 \le \mathrm{limit}$
- 追加流量が `Cap` に収まる

**計算量**

- 追加流量 $F$ に対し $O(F(V+E))$ 時間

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

## change_edge(i, cap, flow)

```cpp
void g.change_edge(int i, Cap cap, Cap flow)
```

辺番号 $i$ の容量と流量を変更します。

**制約**

- $0 \le i < E$
- `change_edge(i, cap, flow)` では $0 \le \mathrm{flow} \le \mathrm{cap}$
- 最大流計算を続ける場合は流量保存則を満たす

**計算量**

- $\Theta(1)$ 時間

## min_cut(s)

```cpp
std::vector<bool> g.min_cut(int s)
```

残余グラフで $s$ から各頂点へ到達可能かを返します。最大流を流した後なら最小カットの片側を表します。

**制約**

- $0 \le s < V$

**計算量**

- $\Theta(V+E)$ 時間

## 使用例

```cpp
#include "src/flow/FordFulkerson.hpp"

int main() {
    FordFulkerson<int> g(2);
    g.add_edge(0, 1, 5);
    assert(g.flow(0, 1, 2) == 2);
    assert(g.flow(0, 1) == 3);
}
```

## 参考

- [ResidualGraph](ResidualGraph.hpp.html) は [AtCoder Library の maxflow.hpp](https://github.com/atcoder/ac-library/blob/master/atcoder/maxflow.hpp)（CC0 1.0）を一部改変したものです。
