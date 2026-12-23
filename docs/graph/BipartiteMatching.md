---
title: "BipartiteMatching"
documentation_of: //src/graph/BipartiteMatching.hpp
---

Hopcroft–Karp 法で二部グラフの最大マッチングを求めます。増加路の探索に再帰は使いません。

## コンストラクタ

```cpp
BipartiteMatching graph(int L, int R)
```

左側に $L$ 頂点、右側に $R$ 頂点を持つ、辺のない二部グラフを作ります。

**制約**

- $0 \le L$、$0 \le R$、$L+R \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(L)$

## add_edge(left, right)

```cpp
void graph.add_edge(int left, int right)
```

左側の頂点 `left` と右側の頂点 `right` を結ぶ辺を $1$ 本追加します。頂点番号は左右それぞれ 0-indexed です。多重辺を許します。

**制約**

- $0 \le \mathrm{left} < L$、$0 \le \mathrm{right} < R$
- 追加後の辺数は $1 \le M \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## solve()

```cpp
std::vector<std::pair<int, int>> graph.solve() const
```

最大マッチングを $1$ つ求め、選んだ辺 `{left, right}` を左側の頂点番号の昇順に並べて返します。辺を追加して再度呼び出すと、最初から計算します。

**計算量**

頂点数を $V=L+R$、辺数を $M$ とします。

- $O((V+M)\sqrt V)$ 時間
- グラフを含めて $O(V+M)$ 空間

## 使用例

```cpp
#include "src/graph/BipartiteMatching.hpp"

int main() {
    BipartiteMatching graph(2, 3);
    graph.add_edge(0, 0);
    graph.add_edge(0, 2);
    graph.add_edge(1, 0);
    auto pairs = graph.solve();
    assert((pairs == std::vector<std::pair<int, int>>{ {0, 2}, {1, 0}}));
}
```
