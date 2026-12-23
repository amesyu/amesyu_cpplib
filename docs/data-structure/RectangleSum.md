---
title: "RectangleSum"
documentation_of: //src/data-structure/RectangleSum.hpp
---

`RectangleSum<C, T> rs` は、長方形に含まれる点の重みの総和をオフラインで求めます。`C` は座標の型、`T` は重みと総和の型です。

## add(x, y, w)

```cpp
void rs.add(C x, C y, T w)
```

座標 $(x,y)$ に重み $w$ の点を登録します。同じ座標に複数の点を登録すると、すべての重みを足します。

**計算量**

- amortized $\Theta(1)$ 時間

## query(l, r, d, u)

```cpp
int rs.query(C l, C r, C d, C u)
```

半開区間 $[l,r) \times [d,u)$ のクエリを登録し、0-indexed のクエリ番号を返します。幅または高さが $0$ のとき、答えは $0$ です。

**制約**

- $l \le r$ かつ $d \le u$

**計算量**

- amortized $\Theta(1)$ 時間

## run()

```cpp
std::vector<T> rs.run() const
```

各クエリの答えを登録順に返します。`query(l, r, d, u)` の後に追加した点も含め、呼び出し時点の全点を使います。

$x$ 座標の昇順に走査し、$y$ 座標を圧縮した Fenwick Tree で重みを管理します。各クエリでは $x < r$ の点の区間和から $x < l$ の点の区間和を引きます。

**制約**

- 点数を $N$、クエリ数を $Q$ として $0 \le N,Q \le 10^8$
- 重みの加減算の途中結果が `T` に収まる

**計算量**

- 点数を $N$、クエリ数を $Q$ として $O((N+Q)\log(N+Q))$ 時間、$O(N+Q)$ 空間

## 使用例

```cpp
#include "src/data-structure/RectangleSum.hpp"

int main() {
    RectangleSum<int, long long> rs;
    rs.add(1, 2, 5);
    rs.add(3, 2, 8);
    rs.query(1, 3, 2, 4);
    rs.query(1, 4, 2, 4);
    assert((rs.run() == std::vector<long long>{5, 13}));
}
```
