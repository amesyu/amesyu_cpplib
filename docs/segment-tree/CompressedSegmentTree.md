---
title: "CompressedSegmentTree"
documentation_of: //src/segment-tree/CompressedSegmentTree.hpp
---

更新する座標を先に全て登録し、座標圧縮したセグメント木で一点代入と区間積の取得を行います。

`add_key(p)` で座標を登録し、`build()` を $1$ 回呼んでから更新・取得します。登録していない座標の値は常に `M::e()` です。登録後の異なる座標の数を $K$ とします。

[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。座標の型 `Key` の既定値は `long long` で、`std::pair` など比較できる型も使えます。

計算量は、これら $2$ 種類のオラクル、座標の比較、値と座標のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

座標を先に登録できない場合は [DynamicSegmentTree](DynamicSegmentTree.hpp.html) を使います。

## コンストラクタ

```cpp
compressed_segtree<M, Key> seg
```

座標を $1$ つも登録していない状態から始めます。

**制約**

- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- $O(1)$ 時間

## add_key(p), build()

```cpp
void seg.add_key(Key p)
void seg.build()
```

`add_key(p)` は更新する座標 $p$ を登録し、`build()` は登録を締め切って全ての値を `M::e()` で初期化します。

同じ座標を何度登録しても構いません。区間の端点や、取得するだけの座標は登録不要です。

**制約**

- `add_key(p)` は `build()` の前に呼ぶ
- `add_key(p)` を呼ぶ回数 $A$ は $0 \le A \le 10^8$
- `build()` は $1$ 回だけ呼ぶ

**計算量**

- `add_key(p)` は amortized $O(1)$ 時間
- `build()` は $O(A\log A)$ 時間、$O(A)$ 空間

## set(p, x), get(p)

```cpp
void seg.set(Key p, S x)
S seg.get(Key p)
```

`set(p, x)` は座標 $p$ に $x$ を代入し、`get(p)` は座標 $p$ の値を返します。`get(p)` は未登録の座標には `M::e()` を返します。

**制約**

- `build()` の後に呼ぶ
- `set(p, x)` の $p$ は登録済み

**計算量**

- どちらも $O(\log K)$ 時間

## prod(l, r), all_prod()

```cpp
S seg.prod(Key l, Key r)
S seg.all_prod()
```

`prod(l, r)` は座標が $[l,r)$ に入る値の積を座標の昇順に、`all_prod()` は全体の積を返します。該当する座標がなければ `M::e()` です。

**制約**

- `build()` の後に呼ぶ
- `prod(l, r)` では $l \le r$

**計算量**

- `prod(l, r)` は $O(\log K)$ 時間
- `all_prod()` は $O(1)$ 時間

## key_count()

```cpp
int seg.key_count()
```

登録した異なる座標の数 $K$ を返します。

**制約**

- `build()` の後に呼ぶ

**計算量**

- $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/CompressedSegmentTree.hpp"

int main() {
    compressed_segtree<monoid::Sum<>> seg;
    seg.add_key(1000000000);
    seg.add_key(-7);
    seg.build();
    seg.set(-7, 3);
    seg.set(1000000000, 5);
    assert(seg.prod(-10, 0) == 3);
    assert(seg.all_prod() == 8);
}
```
