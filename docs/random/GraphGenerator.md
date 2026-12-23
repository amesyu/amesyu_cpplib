---
title: "GraphGenerator"
documentation_of: //src/random/GraphGenerator.hpp
---

多重辺と自己ループのないグラフの辺リスト `Edges` を返します。頂点数を $N$、辺数を $M$ とします。

計算量は一様乱数の生成 $1$ 回を定数時間として示します。

## コンストラクタ

```cpp
GraphGenerator gen{}
GraphGenerator gen(std::uint64_t seed)
```

`seed` を省略すると、[RandomGenerator](RandomGenerator.hpp.html) が現在時刻と生成回数からシードを決めます。同じ `seed` で同じ操作を行うと、同じグラフを再現できます。

**制約**

- `seed` を指定する場合は $1 \le \mathrm{seed}$

## random(N, M), dag(N, M)

```cpp
Edges gen.random(int N, int M)
Edges gen.dag(int N, int M)
```

`random(N, M)` は無向グラフ、`dag(N, M)` は有向非巡回グラフを生成します。

**制約**

- `random(N, M)` では $0 \le N$
- `dag(N, M)` では $0 \le N \le 10^8$
- $0 \le M \le \min(10^8,N(N-1)/2)$

**計算量**

- `random(N, M)` は expected $\Theta(M\log N)$ 時間
- `dag(N, M)` は expected $\Theta(N+M\log N)$ 時間

## bipartite(L, R, M)

```cpp
Edges gen.bipartite(int L, int R, int M)
```

左側の頂点番号が $[0,L)$、右側が $[L,L+R)$ の二部グラフを生成します。

**制約**

- $0 \le L,R$
- $L+R \le 2^{31}$
- $0 \le M \le \min(10^8,LR)$

**計算量**

- expected $\Theta(M)$ 時間

## planar(N, M)

```cpp
Edges gen.planar(int N, int M)
```

平面グラフを生成します。生成されるグラフの分布は一様ではありません。

**制約**

- $0 \le N \le 10^8$
- $0 \le M \le \frac{N(N-1)}{2}$（$0 \le N \le 2$）
- $0 \le M \le \min(10^8,3N-6)$（$3 \le N$）

**計算量**

- $\Theta(N)$ 時間

## tree(N)

```cpp
Edges gen.tree(int N)
```

[TreeGenerator](TreeGenerator.hpp.html) の `random(N)` でラベル付き木を生成します。

**制約**

- $1 \le N \le 10^8$

**計算量**

- $\Theta(N\log N)$ 時間

## 使用例

```cpp
#include "src/random/GraphGenerator.hpp"

int main() {
    GraphGenerator gen(42);
    auto edges = gen.dag(10, 15);
    assert(edges.size() == 15);
}
```
