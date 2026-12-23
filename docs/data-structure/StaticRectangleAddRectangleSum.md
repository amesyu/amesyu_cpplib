---
title: "StaticRectangleAddRectangleSum"
documentation_of: //src/data-structure/StaticRectangleAddRectangleSum.hpp
---

`StaticRectangleAddRectangleSum<C, T> rs` は、初期値がすべて $0$ の $2$ 次元配列に長方形加算を行い、加算後の長方形和をオフラインで求めます。`C` は座標の型、`T` は加算する値と総和の型です。

## add(l, r, d, u, w)

```cpp
void rs.add(C l, C r, C d, C u, T w)
```

$l \le x < r$ かつ $d \le y < u$ を満たす各要素 $A_{x,y}$ に $w$ を加えます。幅または高さが $0$ なら無視します。

**制約**

- $l \le r$ かつ $d \le u$

**計算量**

- amortized $\Theta(1)$ 時間

## query(l, r, d, u)

```cpp
int rs.query(C l, C r, C d, C u)
```

半開区間 $[l,r) \times [d,u)$ の総和を求めるクエリを登録し、0-indexed のクエリ番号を返します。幅または高さが $0$ のとき、答えは $0$ です。

**制約**

- $l \le r$ かつ $d \le u$

**計算量**

- amortized $\Theta(1)$ 時間

## run()

```cpp
std::vector<T> rs.run() const
```

各クエリの答えを登録順に返します。`query(l, r, d, u)` の後に登録した加算も、全クエリに反映します。

長方形加算を四隅の差分に分けます。差分点 $(a,b,w)$ が $a < x$ かつ $b < y$ のとき、累積和への寄与は $w(x-a)(y-b)$ です。$x$ の昇順に走査し、$w, wa, wb, wab$ の和を Fenwick Tree で管理します。

**制約**

- 加算数を $N$、クエリ数を $Q$ として $0 \le N,Q \le 10^8$
- 座標を `T` に変換でき、`T` で加減算と乗算ができる
- $wab$ やその総和など、計算途中の値が `T` に収まる。大きな整数には `__int128_t`、剰余を求める場合には `ModInt` も使える

**計算量**

- 加算数を $N$、クエリ数を $Q$ として $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間

## 使用例

```cpp
#include "src/data-structure/StaticRectangleAddRectangleSum.hpp"

int main() {
    StaticRectangleAddRectangleSum<int, long long> rs;
    rs.add(0, 2, 0, 3, 5);
    rs.add(1, 3, 1, 2, 2);
    rs.query(1, 2, 1, 2);
    rs.query(0, 3, 0, 3);
    assert((rs.run() == std::vector<long long>{7, 34}));
}
```
