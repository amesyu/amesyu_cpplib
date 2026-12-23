---
title: "PersistentLazySegmentTree"
documentation_of: //src/segment-tree/PersistentLazySegmentTree.hpp
---

過去の版を残したまま、区間に作用を適用した新しい版を作れます。どの版でも区間積を求められます。

要素数を $N$ とします。[`monoid::LazyMonoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。さらに、作用の型 `M::F`、作用を値に適用する `M::mapping(f, x)`、`g` の後に `f` を適用する合成 `M::composition(f, g)`、恒等作用を返す `M::id()` を定義します。

計算量は、これら $5$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

型 `M` は [LazySegmentTree](LazySegmentTree.hpp.html) と共通です。

長さ $N$ の列を $Q$ 回更新し、すべての版を保持する場合は、更新に合計 $O(Q\log N)$ の追加空間を使います。

## コンストラクタ

```cpp
persistent_lazy_segtree<M> seg(int N = 0)
persistent_lazy_segtree<M> seg(const std::vector<S>& a)
```

全要素が `M::e()` の長さ $N$ の列、または配列 `a` で初期化した列を作ります。

**制約**

- $0 \le N \le 10^8$
- すべての版を保持する場合は $0 \le Q \le 4\times 10^6$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元
- `M::mapping(f, x)` は積に分配できる
- `M::composition(f, g)` は `g` の後に `f` を適用する作用
- `M::id()` は恒等作用

**計算量**

- $O(N)$ 時間、$\Theta(N)$ 空間

## set(p, x), get(p)

```cpp
persistent_lazy_segtree<M> seg.set(int p, S x)
S seg.get(int p)
```

`set(p, x)` は $a_p$ を $x$ に変更した版を返します。`get(p)` はこの版の $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- $O(\log N)$ 時間
- `set(p, x)` の更新ごとの追加空間は $\Theta(\log N)$

## apply(p, f), apply(l, r, f)

```cpp
persistent_lazy_segtree<M> seg.apply(int p, F f)
persistent_lazy_segtree<M> seg.apply(int l, int r, F f)
```

位置 $p$ または半開区間 $[l,r)$ に作用 $f$ を適用した版を返します。

**制約**

- 一点への作用では $0 \le p < N$
- 区間への作用では $0 \le l \le r \le N$

**計算量**

- $O(\log N)$ 時間
- 更新ごとの追加空間は $\Theta(\log N)$

## prod(l, r), all_prod()

```cpp
S seg.prod(int l, int r)
S seg.all_prod()
```

`prod(l, r)` は $[l,r)$ の積を左から右の順に、`all_prod()` は列全体の積を返します。空区間の積は `M::e()` です。

**制約**

- `prod(l, r)` では $0 \le l \le r \le N$

**計算量**

- `prod(l, r)` は $O(\log N)$ 時間
- `all_prod()` は $O(1)$ 時間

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
