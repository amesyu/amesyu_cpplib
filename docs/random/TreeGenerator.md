---
title: "TreeGenerator"
documentation_of: //src/random/TreeGenerator.hpp
---

`Edges` は頂点番号の組の列です。各メソッドは 0 始まりの頂点番号で $N-1$ 本の辺を返し、出力を含めて $\Theta(N)$ 空間を使います。

計算量は一様乱数の生成 1 回を定数時間として示します。

## コンストラクタ

```cpp
TreeGenerator gen(std::uint64_t seed = 88172645463325252ULL)
```

指定したシードで初期化します。

**制約**

- $1 \le \mathrm{seed} \le 2^{64}-1$

## random

```cpp
Edges gen.random(int N)
```

一様ランダムなラベル付き木を生成します。

**制約**

- $1 \le N \le 2^{31}-1$

**計算量**

- $\Theta(N\log N)$ 時間

## path, star, caterpillar, complete

```cpp
Edges gen.path(int N)
Edges gen.star(int N)
Edges gen.caterpillar(int N, int spine)
Edges gen.complete(int N, int arity = 2)
```

それぞれパス、ウニグラフ、背骨の頂点数が `spine` のムカデグラフ、分岐数が `arity` の完全多分木を生成します。

**制約**

- $1 \le N \le 10^8$
- `caterpillar` では $1 \le \mathrm{spine} \le N$
- `complete` では $1 \le \mathrm{arity}$

**計算量**

- $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/random/TreeGenerator.hpp"

int main() {
    TreeGenerator gen(42);
    auto edges = gen.caterpillar(10, 4);
    assert(edges.size() == 9);
}
```
