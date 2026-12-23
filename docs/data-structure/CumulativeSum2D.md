---
title: "CumulativeSum2D"
documentation_of: //src/data-structure/CumulativeSum2D.hpp
---

$2$ 次元の累積和を扱います。

## コンストラクタ

```cpp
CumulativeSum2D<T> s(const std::vector<std::vector<U>>& a)
```

配列 `a` の累積和を前計算します。

**制約**

- $0 \le H,W \le 10^8$
- $HW \le 10^8$
- `a` は $H$ 行で各行の長さは $W$
- 空の配列では $W=0$
- 途中の和と差が `T` に収まる

**計算量**

- 時間・空間ともに $\Theta(HW)$

## prod(x1, y1, x2, y2)

```cpp
T s.prod(int x1, int y1, int x2, int y2)
```

行 $[x_1,x_2)$、列 $[y_1,y_2)$ の矩形和を返します。

**制約**

- $0 \le x_1 \le x_2 \le H$
- $0 \le y_1 \le y_2 \le W$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/CumulativeSum2D.hpp"

int main() {
    std::vector<std::vector<int>> a = { {1, 2}, {3, 4}};
    CumulativeSum2D<> s(a);
    assert(s.prod(0, 1, 2, 2) == 6);
}
```
