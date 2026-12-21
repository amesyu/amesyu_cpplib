---
title: "PersistentLazySegmentTree"
documentation_of: //src/segment-tree/PersistentLazySegmentTree.hpp
---

更新前の版を残したまま新しい版を作れます。型 `M` は [LazySegmentTree](LazySegmentTree.hpp.html) と共通です。要素数を $N$、モノイド演算・作用 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
persistent_lazy_segtree<M> seg(int N = 0)
persistent_lazy_segtree<M> seg(const std::vector<S>& a)
```

全要素が `M::e()` の長さ $N$ の列、または配列 `a` で初期化した列を作ります。

**制約**

- $0 \le N \le 10^8$
- `op` は結合則を満たす
- `e()` はその単位元
- `mapping` は積に分配できる
- `composition(f, g)` は `g` の後に `f` を適用する作用
- `id()` は恒等作用

**計算量**

- $O(CN)$ 時間。演算が定数時間の場合は $\Theta(N)$ 時間、$\Theta(N)$ 空間

## set, get

```cpp
persistent_lazy_segtree<M> seg.set(int p, S x)
S seg.get(int p)
```

`set` は $a_p$ を $x$ に変更した版を返します。`get` はこの版の $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `set` の更新ごとの追加空間は $\Theta(\log N)$

## apply

```cpp
persistent_lazy_segtree<M> seg.apply(int p, F f)
persistent_lazy_segtree<M> seg.apply(int l, int r, F f)
```

位置 $p$ または半開区間 $[l,r)$ に作用 $f$ を適用した版を返します。

**制約**

- 一点への作用では $0 \le p < N$
- 区間への作用では $0 \le l \le r \le N$

**計算量**

- $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- 更新ごとの追加空間は $\Theta(\log N)$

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
#include "src/segment-tree/PersistentLazySegmentTree.hpp"
#include "src/monoid/MinCount.hpp"

using M = MinCount<long long>;

int main() {
    using Tree = persistent_lazy_segtree<M>;
    Tree a(std::vector<M::S>{ {3}, {1}, {2}});
    auto b = a.apply(0, 2, 5);
    assert(a.all_prod().min == 1 && b.all_prod().min == 2);
}
```
