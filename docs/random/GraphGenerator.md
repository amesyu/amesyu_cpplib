---
title: "GraphGenerator"
documentation_of: //src/random/GraphGenerator.hpp
---

多重辺と自己ループのないグラフの辺リスト `Edges` を返します。頂点数を $N$、辺数を $M$ とします。

計算量は一様乱数の生成 1 回を定数時間として示します。

## コンストラクタ

```cpp
GraphGenerator gen(std::uint64_t seed = 88172645463325252ULL)
```

指定したシードで初期化します。

**制約**

- $1 \le \mathrm{seed} \le 2^{64}-1$

## random, dag

```cpp
Edges gen.random(int N, int M)
Edges gen.dag(int N, int M)
```

`random` は無向グラフ、`dag` は有向非巡回グラフを生成します。

**制約**

- `random` では $0 \le N \le 2^{31}-1$
- `dag` では $0 \le N \le 10^8$
- $0 \le M \le \min\left(2^{31}-1,\frac{N(N-1)}{2}\right)$

**計算量**

- `random` は expected $\Theta(M\log N)$ 時間
- `dag` は expected $\Theta(N+M\log N)$ 時間

## bipartite

```cpp
Edges gen.bipartite(int L, int R, int M)
```

左側の頂点番号が $[0,L)$、右側が $[L,L+R)$ の二部グラフを生成します。

**制約**

- $0 \le L \le 2^{31}-1$
- $0 \le R \le 2^{31}-1$
- $L+R \le 2^{31}$
- $0 \le M \le \min(10^8,LR)$

**計算量**

- expected $\Theta(M)$ 時間

## planar

```cpp
Edges gen.planar(int N, int M)
```

平面グラフを生成します。生成されるグラフの分布は一様ではありません。

**制約**

- $0 \le N \le 10^8$
- $0 \le M \le \frac{N(N-1)}{2}$（$0 \le N \le 2$）
- $0 \le M \le 3N-6$（$3 \le N$）

**計算量**

- $\Theta(N)$ 時間

## tree

```cpp
Edges gen.tree(int N)
```

[TreeGenerator](TreeGenerator.hpp.html) の `random` でラベル付き木を生成します。

**制約**

- $1 \le N \le 2^{31}-1$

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
