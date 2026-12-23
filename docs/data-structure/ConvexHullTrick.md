---
title: "ConvexHullTrick"
documentation_of: //src/data-structure/ConvexHullTrick.hpp
---

`ConvexHullTrick<T> cht` は直線の集合に対する最小値を管理します。

## add_line(a, b)

```cpp
void cht.add_line(T a, T b)
```

直線 $y=ax+b$ を追加します。

**制約**

- 追加する直線の傾き $a$ は広義単調減少
- `T` が整数型の場合、傾きの差と切片の差の積が符号付き `__int128` に収まること。個々の係数が `long long` に収まっていても、両端に近い値を使うと積が範囲を超えることがあります。

**計算量**

- amortized $\Theta(1)$ 時間

## query(x), query_monotone(x)

```cpp
T cht.query(T x)
T cht.query_monotone(T x)
```

座標 $x$ での最小値を返します。

**制約**

- 保持する直線の本数は $1 \le N \le 10^8$
- `T` が整数型の場合、各直線の評価で計算する $ax$ と $ax+b$ が符号付き `__int128` に収まる
- 最小値が `T` に収まる
- `query_monotone(x)` に渡す $x$ は広義単調増加
- 以降の `query(x)` でも直前の `query_monotone(x)` より小さい $x$ は使わない

**計算量**

- 保持する直線が $N$ 本のとき `query(x)` は $\Theta(\log N)$ 時間
- `query_monotone(x)` は amortized $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/ConvexHullTrick.hpp"

int main() {
    ConvexHullTrick<> hull;
    hull.add_line(2, 1);
    hull.add_line(-1, 4);
    assert(hull.query(0) == 1);
    assert(hull.query_monotone(3) == 1);
}
```
