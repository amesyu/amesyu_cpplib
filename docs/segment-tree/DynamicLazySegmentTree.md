---
title: "DynamicLazySegmentTree"
documentation_of: //src/segment-tree/DynamicLazySegmentTree.hpp
---

広い整数座標への区間作用と区間積の取得を、使う区間を先に登録せずに行う遅延セグメント木です。

対象の座標を $[\mathrm{lo},\mathrm{hi})$、その幅を $W=\mathrm{hi}-\mathrm{lo}$ とします。全体を区間に分けて平衡二分木で持ち、更新の端点で区間を分割します。分割後の区間の数を $K$ とすると、使用する空間は $\Theta(K)$ です。$Q$ 回の更新後は $K \le \min(2Q+1,W)$ です（$W \ge 1$ のとき）。

型 `M` は [`monoid::LazyMonoid`](../monoid/Monoid.hpp.html) を満たすものとし、`M::S`、`M::op(a, b)`、`M::e()`、`M::F`、`M::mapping(f, x)`、`M::composition(f, g)`、`M::id()` の意味は [LazySegmentTree](LazySegmentTree.hpp.html) と同じです。座標の整数型 `Key` の既定値は `long long` です。

計算量は、これら $5$ 種類のオラクル、`init(a, b)`、探索の判定 `g(x)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

使う区間を先に全て登録できる場合は、[CompressedLazySegmentTree](CompressedLazySegmentTree.hpp.html) の方が高速です。

## コンストラクタ

```cpp
dynamic_lazy_segtree<M, Key> seg(Key N, Init init)
dynamic_lazy_segtree<M, Key> seg(Key lo, Key hi, Init init)
```

対象を $[0,N)$ または $[\mathrm{lo},\mathrm{hi})$ とし、`init(a, b)` で初期値を与えます。

`init(a, b)` は座標 $[a,b)$ の初期値の積を `M::S` で返します。例えば全て $0$ の列の区間和なら `{0, int(b - a)}`、全て $0$ の列の最小値なら `0` です。空でない区間にだけ、更新中や取得中にも呼ばれます。

**制約**

- 長さ指定では $0 \le N$
- 範囲指定では $\mathrm{lo} \le \mathrm{hi}$
- `init(a, b)` は同じ引数に対して同じ値を返し、$a<m<b$ について `M::op(init(a, m), init(m, b))` と一致する
- `M::S` が持つ区間の長さなどが型に収まる。[RangeSum](../monoid/RangeSum.hpp.html) の `len` は `int` なので $W \le 2^{31}-1$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元
- `M::mapping(f, x)` は積に分配できる
- `M::id()` は恒等作用

**計算量**

- $O(1)$ 時間

## set(p, x), get(p)

```cpp
void seg.set(Key p, S x)
S seg.get(Key p)
```

`set(p, x)` は座標 $p$ に $x$ を代入し、`get(p)` は座標 $p$ の値を返します。

**制約**

- $\mathrm{lo} \le p < \mathrm{hi}$
- 更新後の区間の数は $K \le 10^8$

**計算量**

- `set(p, x)` は amortized $O(\log K)$ 時間。区間は高々 $2$ 個増える
- `get(p)` は $O(\log K)$ 時間

## apply(p, f), apply(l, r, f)

```cpp
void seg.apply(Key p, F f)
void seg.apply(Key l, Key r, F f)
```

座標 $p$ または半開区間 $[l,r)$ の各座標に作用 $f$ を適用します。空区間なら何もしません。

**制約**

- 一点への作用では $\mathrm{lo} \le p < \mathrm{hi}$
- 区間への作用では $\mathrm{lo} \le l \le r \le \mathrm{hi}$
- 更新後の区間の数は $K \le 10^8$

**計算量**

- amortized $O(\log K)$ 時間。区間は高々 $2$ 個増える

## prod(l, r), all_prod()

```cpp
S seg.prod(Key l, Key r)
S seg.all_prod()
```

`prod(l, r)` は $[l,r)$ の積を座標の昇順に、`all_prod()` は全体の積を返します。空区間の積は `M::e()` です。

**制約**

- `prod(l, r)` では $\mathrm{lo} \le l \le r \le \mathrm{hi}$

**計算量**

- `prod(l, r)` は $O(\log K)$ 時間
- `all_prod()` は $O(1)$ 時間

## max_right(l, g), min_left(r, g)

```cpp
Key seg.max_right(Key l, G g)
Key seg.min_left(Key r, G g)
```

`max_right(l, g)` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left(r, g)` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right(l, g)` では $\mathrm{lo} \le l \le \mathrm{hi}$
- `min_left(r, g)` では $\mathrm{lo} \le r \le \mathrm{hi}$
- `g(x)` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- どちらも $O(\log K+\log W)$ 時間。境界が区間の途中にあるときは、その区間内を二分探索する

## node_count()

```cpp
int seg.node_count()
```

分割後の区間の数 $K$ を返します。取得と探索では増えません。

**計算量**

- $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/RangeSum.hpp"
#include "src/segment-tree/DynamicLazySegmentTree.hpp"

int main() {
    using M = monoid::RangeAddSum<>;
    dynamic_lazy_segtree<M> seg(1000000000, [](long long a, long long b) {
        return M::S{0, int(b - a)};
    });
    seg.apply(0, 1000000000, 2);
    seg.apply(10, 20, 3);
    assert(seg.prod(15, 25).sum == 35);
    assert(seg.max_right(10, [](M::S s) { return s.sum <= 54; }) == 22);
}
```

長さ $10^9$ のゼロ列に区間加算を行い、区間和と、和が $54$ 以下となる最大の右端を求めます。

## 仕組み

各ノードは区間 $[a,b)$ と、その区間がこれまでに受けた作用の合成 $f$ を持ちます。区間の積は `M::mapping(f, init(a, b))` なので、途中の $m$ で分割しても `init(a, m)` と `init(m, b)` から両側の積を求められます。

更新では端点 $l,r$ を含む区間を先に分割し、AVL 木の部分木ごとに作用を遅延させます。取得では、端にかかる区間の積を `init(a, b)` から直接求めるため、木を変更しません。
