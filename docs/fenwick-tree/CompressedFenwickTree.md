---
title: "CompressedFenwickTree"
documentation_of: //src/fenwick-tree/CompressedFenwickTree.hpp
---

更新する座標を先に全て登録し、座標圧縮した Fenwick 木で一点加算と区間和の取得を行います。

`add_key(p)` で座標を登録し、`build()` を $1$ 回呼んでから更新・取得します。登録していない座標の値は常に $0$ です。登録後の異なる座標の数を $K$ とします。

値型 `T` と座標の型 `Key` の既定値はともに `long long` です。`Key` には `std::pair` など比較できる型も使えます。計算量は、値の演算と座標の比較・コピーが定数時間で動くと仮定して示します。

座標を先に登録できない場合は [DynamicFenwickTree](DynamicFenwickTree.hpp.html) を使います。

## コンストラクタ

```cpp
CompressedFenwickTree<T, Key> bit
```

座標を $1$ つも登録していない状態から始めます。

**計算量**

- $\Theta(1)$ 時間

## add_key(p), build()

```cpp
void bit.add_key(Key p)
void bit.build()
```

`add_key(p)` は更新する座標 $p$ を登録し、`build()` は登録を締め切って全ての値を $0$ で初期化します。

同じ座標を何度登録しても構いません。区間の端点は登録不要です。

**制約**

- `add_key(p)` は `build()` の前に呼ぶ
- `add_key(p)` を呼ぶ回数 $A$ は $0 \le A \le 10^8$
- `build()` は $1$ 回だけ呼ぶ

**計算量**

- `add_key(p)` は amortized $O(1)$ 時間
- `build()` は $O(A\log A)$ 時間、$O(A)$ 空間

## add(p, x), set(p, x)

```cpp
void bit.add(Key p, T x)
void bit.set(Key p, T x)
```

`add(p, x)` は座標 $p$ に $x$ を加算し、`set(p, x)` は $x$ を代入します。

**制約**

- `build()` の後に呼ぶ
- $p$ は登録済み
- 和と差が `T` に収まる

**計算量**

- $O(\log K)$ 時間

## get(r), sum(l, r), all_sum()

```cpp
T bit.get(Key r)
T bit.sum(Key l, Key r)
T bit.all_sum()
```

`get(r)` は $r$ 未満の座標、`sum(l, r)` は $[l,r)$ に入る座標、`all_sum()` は全ての座標の値の和を返します。

**制約**

- `build()` の後に呼ぶ
- `sum(l, r)` では $l \le r$

**計算量**

- $O(\log K)$ 時間

## key_count()

```cpp
int bit.key_count()
```

登録した異なる座標の数 $K$ を返します。

**制約**

- `build()` の後に呼ぶ

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/fenwick-tree/CompressedFenwickTree.hpp"

int main() {
    CompressedFenwickTree<> bit;
    bit.add_key(1000000000);
    bit.add_key(-7);
    bit.build();
    bit.add(-7, 3);
    bit.add(1000000000, 5);
    assert(bit.sum(-10, 0) == 3 && bit.get(1000000000) == 3);
    assert(bit.all_sum() == 8);
}
```
