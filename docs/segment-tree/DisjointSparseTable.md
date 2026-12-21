---
title: "DisjointSparseTable"
documentation_of: //src/segment-tree/DisjointSparseTable.hpp
---

更新しない配列で `prod(l, r)` により `[l, r)` の積を取得します。結合則と単位元があれば、和のように冪等でない演算にも使えます。

要素数を $N$、モノイド演算 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
DisjointSparseTable<M> t(const std::vector<S>& a)
DisjointSparseTable<M> t(int N)
```

配列 `a` の区間積を前計算します。長さ指定の場合は全要素を `M::e()` とします。

**制約**

- $0 \le N \le 2^{30}-2$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- $O(CN \log N)$ 時間。演算が定数時間の場合は $\Theta(N \log N)$ 時間
- $\Theta(N \log N)$ 空間

## get, prod

```cpp
S t.get(int p)
S t.prod(int l, int r)
```

`get` は $a_p$ を、`prod` は $[l,r)$ の積を返します。空区間では `M::e()` を返します。

**制約**

- `get` では $0 \le p < N$
- `prod` では $0 \le l \le r \le N$

**計算量**

- どちらも $O(C)$ 時間。演算が定数時間の場合は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/DisjointSparseTable.hpp"

int main() {
    DisjointSparseTable<monoid::Sum<>> table(std::vector<long long>{2, 3, 4});
    assert(table.prod(1, 3) == 7);
}
```
