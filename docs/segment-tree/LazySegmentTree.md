---
title: "LazySegmentTree"
documentation_of: //src/segment-tree/LazySegmentTree.hpp
---

`lazy_segtree<M>` に `monoid::LazyMonoid` を満たす型を渡します。区間積の型 `S`、演算 `op`、単位元 `e()` に加え、作用の型 `F`、`mapping(f, x)`、`composition(f, g)`、恒等写像 `id()` を同じ型に定義します。`composition(f, g)` は $g$ の後に $f$ を適用します。作用は区間積と両立する必要があります。

[区間和とアフィン変換](../monoid/RangeSum.hpp.html) や [区間の最小値・最大値と chmin、chmax](../monoid/RangeMinMax.hpp.html) にも定義済みの型があります。

以下では、作用を含むモノイド演算 1 回の時間の上限を $C$ とし、値のコピーは定数時間とします。

## コンストラクタ

```cpp
lazy_segtree<M> seg(int N)
lazy_segtree<M> seg(const std::vector<S>& a)
```

長さ $N$ の列を作ります。長さ指定なら全要素を `M::e()` とし、配列指定なら `a` の各要素を初期値とします。

**制約**

- $0 \le N \le 10^8$
- `op` は結合則を満たす
- `e()` はその単位元
- 作用は区間積に分配できる
- `id()` は恒等作用

**計算量**

- 長さ指定は $O(N+C)$、配列指定は $O(CN)$ 時間
- 演算が定数時間の場合はどちらも $\Theta(N)$ 時間、$\Theta(N)$ 空間

## set, get

```cpp
void seg.set(int p, S x)
S seg.get(int p)
```

`set` は $a_p$ に $x$ を代入し、`get` は $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- どちらも $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間

## apply

```cpp
void seg.apply(int p, F f)
void seg.apply(int l, int r, F f)
```

位置 $p$ または半開区間 $[l,r)$ の各要素に作用 $f$ を適用します。

**制約**

- 一点への作用では $0 \le p < N$
- 区間への作用では $0 \le l \le r \le N$

**計算量**

- $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間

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
- `all_prod` と空でない全区間の `prod(0, N)` は $\Theta(1)$ 時間

## max_right, min_left

```cpp
int seg.max_right(int l, G g)
int seg.min_left(int r, G g)
```

`max_right` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right` では $0 \le l \le N$
- `min_left` では $0 \le r \le N$
- `g` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- `g` 1 回の時間の上限を $G$ とすると $O((C+G)\log N)$ 時間
- 演算と判定が定数時間の場合は $\Theta(\log N)$ 時間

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
