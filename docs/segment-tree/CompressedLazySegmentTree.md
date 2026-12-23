---
title: "CompressedLazySegmentTree"
documentation_of: //src/segment-tree/CompressedLazySegmentTree.hpp
---

更新・取得する区間を先に全て登録し、座標圧縮した遅延セグメント木で広い整数座標への区間作用と区間積の取得を行います。

`add_range(l, r)` と `add_key(p)` で区間を登録し、`build(init)` を $1$ 回呼んでから使います。登録した端点を境界とし、隣り合う境界の間にある座標を $1$ つの葉にまとめます。異なる境界の数を $K$ とします。

型 `M` は [`monoid::LazyMonoid`](../monoid/Monoid.hpp.html) を満たすものとし、`M::S`、`M::op(a, b)`、`M::e()`、`M::F`、`M::mapping(f, x)`、`M::composition(f, g)`、`M::id()` の意味は [LazySegmentTree](LazySegmentTree.hpp.html) と同じです。座標の整数型 `Key` の既定値は `long long` です。

計算量は、これら $5$ 種類のオラクル、`init(a, b)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

区間を先に登録できない場合は [DynamicLazySegmentTree](DynamicLazySegmentTree.hpp.html) を使います。

## コンストラクタ

```cpp
compressed_lazy_segtree<M, Key> seg
```

区間を $1$ つも登録していない状態から始めます。

**制約**

- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元
- `M::mapping(f, x)` は積に分配できる
- `M::id()` は恒等作用

**計算量**

- $O(1)$ 時間

## add_range(l, r), add_key(p)

```cpp
void seg.add_range(Key l, Key r)
void seg.add_key(Key p)
```

`add_range(l, r)` は半開区間 $[l,r)$ を、`add_key(p)` は一点 $[p,p+1)$ を登録します。

更新だけでなく、取得する区間も登録します。同じ区間を何度登録しても構いません。空区間は無視します。

**制約**

- `build(init)` の前に呼ぶ
- `add_range(l, r)` では $l \le r$
- `add_key(p)` では $p+1$ が `Key` に収まる
- 登録する回数の合計 $A$ は $0 \le A \le 10^8$

**計算量**

- amortized $O(1)$ 時間

## build(init)

```cpp
void seg.build(Init init)
```

`build(init)` は登録を締め切り、隣り合う境界 $a<b$ ごとに `init(a, b)` を葉の初期値とします。

`init(a, b)` は座標 $[a,b)$ の初期値の積を `M::S` で返します。例えば全て $0$ の列の区間和なら `{0, int(b - a)}`、全て $0$ の列の最小値なら `0` です。長さによって積が変わるため、初期値は省略できません。

**制約**

- $1$ 回だけ呼ぶ
- `M::S` が持つ区間の長さなどが型に収まる。[RangeSum](../monoid/RangeSum.hpp.html) の `len` は `int` なので、最小の境界から最大の境界までの長さは $2^{31}-1$ 以下

**計算量**

- $O(A\log A)$ 時間、$O(A)$ 空間

## set(p, x), get(p)

```cpp
void seg.set(Key p, S x)
S seg.get(Key p)
```

`set(p, x)` は座標 $p$ に $x$ を代入し、`get(p)` は座標 $p$ の値を返します。

**制約**

- `build(init)` の後に呼ぶ
- $p$ と $p+1$ がともに境界として登録済み

**計算量**

- どちらも $O(\log K)$ 時間

## apply(p, f), apply(l, r, f)

```cpp
void seg.apply(Key p, F f)
void seg.apply(Key l, Key r, F f)
```

座標 $p$ または半開区間 $[l,r)$ の各座標に作用 $f$ を適用します。空区間なら何もしません。

**制約**

- `build(init)` の後に呼ぶ
- 一点への作用では $p$ と $p+1$ がともに境界として登録済み
- 区間への作用では $l \le r$。$l<r$ なら $l$ と $r$ がともに境界として登録済み

**計算量**

- $O(\log K)$ 時間

## prod(l, r), all_prod()

```cpp
S seg.prod(Key l, Key r)
S seg.all_prod()
```

`prod(l, r)` は $[l,r)$ の積を座標の昇順に、`all_prod()` は最小の境界から最大の境界までの積を返します。空区間の積は `M::e()` です。

`all_prod()` には、登録した区間どうしの間にある座標の初期値も含まれます。

**制約**

- `build(init)` の後に呼ぶ
- `prod(l, r)` では $l \le r$。$l<r$ なら $l$ と $r$ がともに境界として登録済み

**計算量**

- `prod(l, r)` は $O(\log K)$ 時間
- `all_prod()` は $O(1)$ 時間

## leaf_count()

```cpp
int seg.leaf_count()
```

葉の数 $\max(0,K-1)$ を返します。

**制約**

- `build(init)` の後に呼ぶ

**計算量**

- $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/RangeSum.hpp"
#include "src/segment-tree/CompressedLazySegmentTree.hpp"

int main() {
    using M = monoid::RangeAddSum<>;
    compressed_lazy_segtree<M> seg;
    seg.add_range(0, 1000000000);
    seg.add_range(10, 20);
    seg.build([](long long a, long long b) { return M::S{0, int(b - a)}; });
    seg.apply(0, 1000000000, 2);
    seg.apply(10, 20, 3);
    assert(seg.prod(10, 20).sum == 50);
    assert(seg.all_prod().sum == 2000000030);
}
```

長さ $10^9$ のゼロ列に区間加算を行い、区間和を求めます。
