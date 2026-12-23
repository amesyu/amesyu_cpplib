---
title: "DisjointSparseTable"
documentation_of: //src/segment-tree/DisjointSparseTable.hpp
---

更新のない配列の区間積を前計算します。和のように冪等でない演算にも使えます。

要素数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## コンストラクタ

```cpp
DisjointSparseTable<M> t(const std::vector<S>& a)
DisjointSparseTable<M> t(int N)
```

配列 `a` の区間積を前計算します。長さ指定の場合は全要素を `M::e()` とします。

**制約**

- $0 \le N \le 5\times 10^6$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- $O(N \log N)$ 時間
- $\Theta(N \log N)$ 空間

## get(p), prod(l, r)

```cpp
S t.get(int p)
S t.prod(int l, int r)
```

`get(p)` は $a_p$ を、`prod(l, r)` は $[l,r)$ の積を返します。空区間では `M::e()` を返します。

**制約**

- `get(p)` では $0 \le p < N$
- `prod(l, r)` では $0 \le l \le r \le N$

**計算量**

- どちらも $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/DisjointSparseTable.hpp"

int main() {
    DisjointSparseTable<monoid::Sum<>> table(std::vector<long long>{2, 3, 4});
    assert(table.prod(1, 3) == 7);
}
```
