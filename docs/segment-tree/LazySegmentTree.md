---
title: "LazySegmentTree"
documentation_of: //src/segment-tree/LazySegmentTree.hpp
---

`lazy_segtree<M>` は、半開区間 $[l,r)$ の各要素に同じ作用を適用したり、区間の積を求めたりできます。

要素数を $N$ とします。[`monoid::LazyMonoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。さらに、作用の型 `M::F`、作用を値に適用する `M::mapping(f, x)`、`g` の後に `f` を適用する合成 `M::composition(f, g)`、恒等作用を返す `M::id()` を定義します。

計算量は、これら $5$ 種類のオラクル、探索の判定 `g(x)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

[区間和とアフィン変換](../monoid/RangeSum.hpp.html) や [区間の最小値・最大値と chmin、chmax](../monoid/RangeMinMax.hpp.html) にも定義済みの型があります。

## コンストラクタ

```cpp
lazy_segtree<M> seg(int N)
lazy_segtree<M> seg(const std::vector<S>& a)
```

長さ $N$ の列を作ります。長さ指定なら全要素を `M::e()` とし、配列指定なら `a` の各要素を初期値とします。

**制約**

- $0 \le N \le 10^8$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元
- `M::mapping(f, x)` は積に分配できる
- `M::id()` は恒等作用

**計算量**

- どちらも $O(N)$ 時間、$\Theta(N)$ 空間

## set(p, x), get(p)

```cpp
void seg.set(int p, S x)
S seg.get(int p)
```

`set(p, x)` は $a_p$ に $x$ を代入し、`get(p)` は $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- どちらも $O(\log N)$ 時間

## apply(p, f), apply(l, r, f)

```cpp
void seg.apply(int p, F f)
void seg.apply(int l, int r, F f)
```

位置 $p$ または半開区間 $[l,r)$ の各要素に作用 $f$ を適用します。

**制約**

- 一点への作用では $0 \le p < N$
- 区間への作用では $0 \le l \le r \le N$

**計算量**

- $O(\log N)$ 時間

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

## max_right(l, g), min_left(r, g)

```cpp
int seg.max_right(int l, G g)
int seg.min_left(int r, G g)
```

`max_right(l, g)` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left(r, g)` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right(l, g)` では $0 \le l \le N$
- `min_left(r, g)` では $0 \le r \le N$
- `g(x)` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- どちらも $O(\log N)$ 時間

## 使用例

```cpp
#include "src/segment-tree/LazySegmentTree.hpp"
#include "src/monoid/MinCount.hpp"

using M = MinCount<long long>;

int main() {
    std::vector<M::S> a{ {3}, {1}, {2}};
    lazy_segtree<M> seg(a);
    seg.apply(2, 3, -1);
    auto [mn, count] = seg.all_prod();
    assert(mn == 1 && count == 2);
}
```
