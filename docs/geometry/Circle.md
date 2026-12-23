---
title: "Circle"
documentation_of: //src/geometry/Circle.hpp
---

`geometry::Circle` は中心と半径で円を表し、面積の計算や点の内外判定を行います。

## コンストラクタ

```cpp
Circle c(Point center, Real radius)
```

中心 `center`、半径 `radius` の円を作ります。

**制約**

- $0 \le \mathrm{radius}$

## area(), contains(p)

```cpp
Real c.area()
int c.contains(Point p)
```

`area()` は面積を返します。`contains(p)` は点 $p$ が内部なら $1$、円周上なら $0$、外部なら $-1$ を返します。

## 使用例

```cpp
#include "src/geometry/Circle.hpp"

int main() {
    using namespace geometry;
    Circle c({1, 1}, 2);
    assert(c.contains({1, 1}) == 1);
    assert(c.contains({1, 3}) == 0);
}
```
