---
title: "PersistentSegmentTree"
documentation_of: //src/segment-tree/PersistentSegmentTree.hpp
---

更新前の版を残したまま新しい版を作れます。要素数を $N$、モノイド演算 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
persistent_segtree<M> seg(int N = 0)
persistent_segtree<M> seg(const std::vector<S>& a)
```

全要素が `M::e()` の長さ $N$ の列、または配列 `a` で初期化した列を作ります。

**制約**

- 長さ指定では $0 \le N \le 2^{31}-1$
- 配列指定では $0 \le N \le 10^8$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- 長さ指定では時間・空間ともに $\Theta(1)$
- 配列指定では $O(CN)$ 時間。演算が定数時間の場合は $\Theta(N)$ 時間、$\Theta(N)$ 空間

## set, get

```cpp
persistent_segtree<M> seg.set(int p, S x)
S seg.get(int p)
```

`set` は $a_p$ を $x$ に変更した版を返します。`get` はこの版の $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `set` の更新ごとの追加空間は $\Theta(\log N)$

## prod, all_prod

```cpp
S seg.prod(int l, int r)
S seg.all_prod()
```

`prod` は $[l,r)$ の積を左から右の順に、`all_prod` は列全体の積を返します。空区間の積は `M::e()` です。

**制約**

- `prod` では $0 \le l \le r \le N$

**計算量**

- `prod` は $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `all_prod` は $O(C)$ 時間。演算が定数時間の場合は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/PersistentSegmentTree.hpp"

int main() {
    persistent_segtree<monoid::Sum<>> a(8);
    auto b = a.set(3, 7);
    auto c = b.set(1, 2);
    assert(b.all_prod() == 7 && c.prod(1, 4) == 9);
}
```
