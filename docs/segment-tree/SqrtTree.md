---
title: "SqrtTree"
documentation_of: //src/segment-tree/SqrtTree.hpp
---

静的配列の区間積を扱います。`prod(l, r)` は `[l, r)` の順序を保って積を返します。

要素数を $N$、モノイド演算 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
SqrtTree<M> t(const std::vector<S>& a)
```

配列 `a` の区間積を前計算します。

**制約**

- 配列の長さは $0 \le N \le 2^{31}-1$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- $O(CN \log \log N)$ 時間。演算が定数時間の場合は $\Theta(N \log \log N)$ 時間
- $\Theta(N \log \log N)$ 空間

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

- `get` は $\Theta(1)$ 時間
- `prod` は $O(C)$ 時間。演算が定数時間の場合は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/SqrtTree.hpp"

int main() {
    SqrtTree<monoid::Sum<>> t({2, 3, 4, 5});
    assert(t.prod(1, 4) == 12);
}
```
