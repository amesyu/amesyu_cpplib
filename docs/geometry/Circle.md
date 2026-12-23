---
title: "Circle"
documentation_of: //src/geometry/Circle.hpp
---

`geometry::Circle<T>` は中心と半径で円を表し、面積の計算や点の内外判定を行います。

## コンストラクタ

```cpp
Circle<T> c(Point<T> center, T radius)
```

中心 `center`、半径 `radius` の円を作ります。中心座標と半径の型は共通です。

**制約**

- $0 \le \mathrm{radius}$

## area(), contains(p)

```cpp
Real c.area()
int c.contains(Point<T> p)
```

`area()` は面積を返します。`contains(p)` は点 $p$ が内部なら $1$、円周上なら $0$、外部なら $-1$ を返します。整数入力では距離の二乗と半径の二乗を比較します。

## 使用例

```cpp
#include "src/geometry/Circle.hpp"

int main() {
    using namespace geometry;
    Circle<Integer> c({1, 1}, 2);
    assert(c.contains({1, 1}) == 1);
    assert(c.contains({1, 3}) == 0);
}
```
