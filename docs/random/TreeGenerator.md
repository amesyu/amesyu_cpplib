---
title: "TreeGenerator"
documentation_of: //src/random/TreeGenerator.hpp
---

`Edges` は頂点番号の組の列です。各メソッドは 0-indexed の頂点番号で $N-1$ 本の辺を返し、出力を含めて $\Theta(N)$ 空間を使います。

計算量は一様乱数の生成 $1$ 回を定数時間として示します。

## コンストラクタ

```cpp
TreeGenerator gen{}
TreeGenerator gen(std::uint64_t seed)
```

`seed` を省略すると、[RandomGenerator](RandomGenerator.hpp.html) が現在時刻と生成回数からシードを決めます。同じ `seed` で同じ操作を行うと、同じ木を再現できます。

**制約**

- `seed` を指定する場合は $1 \le \mathrm{seed}$

## random(N)

```cpp
Edges gen.random(int N)
```

一様ランダムなラベル付き木を生成します。

**制約**

- $1 \le N$

**計算量**

- $\Theta(N\log N)$ 時間

## path(N), star(N), caterpillar(N, spine), complete(N, arity)

```cpp
Edges gen.path(int N)
Edges gen.star(int N)
Edges gen.caterpillar(int N, int spine)
Edges gen.complete(int N, int arity = 2)
```

それぞれパス、ウニグラフ、背骨の頂点数が `spine` のムカデグラフ、分岐数が `arity` の完全多分木を生成します。

**制約**

- $1 \le N \le 10^8$
- `caterpillar(N, spine)` では $1 \le \mathrm{spine} \le N$
- `complete(N, arity)` では $1 \le \mathrm{arity}$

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
