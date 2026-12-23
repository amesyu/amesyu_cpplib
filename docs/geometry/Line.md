---
title: "Line"
documentation_of: //src/geometry/Line.hpp
---

`geometry::Line<T>` は無限直線を表します。

## コンストラクタ

```cpp
Line<T> l(Point<T> a, Point<T> b)
```

$2$ 点 $a,b$ を通る直線を作ります。

**制約**

- $2$ 点 `a`, `b` が `!equal(a, b)` を満たす

## dir(), contains(p)

```cpp
Point<T> l.dir()
bool l.contains(Point<T> p)
```

`dir()` は方向ベクトル $b-a$、`contains(p)` は $p$ が直線上にあるかを返します。

## parallel(a, b), orthogonal(a, b)

```cpp
bool parallel(Line<T> a, Line<T> b)
bool orthogonal(Line<T> a, Line<T> b)
```

$2$ 直線が平行か、直交するかをそれぞれ返します。

## projection(l, p), reflection(l, p)

```cpp
Point<Real> projection(Line<T> l, Point<T> p)
Point<Real> reflection(Line<T> l, Point<T> p)
```

点 $p$ の直線 $l$ への射影、直線 $l$ に関して $p$ と線対称の位置にある点をそれぞれ返します。

## distance(l, p), distance(a, b)

```cpp
Real distance(Line<T> l, Point<T> p)
Real distance(Line<T> a, Line<T> b)
```

直線と点、または $2$ 直線の最短距離を返します。

## 使用例

```cpp
#include "src/geometry/Line.hpp"

int main() {
    using namespace geometry;
    Line<Integer> l({0, 0}, {1, 0});
    Point<Integer> p{2, 3};
    assert(equal(projection(l, p), {2, 0}));
    assert(equal(reflection(l, p), {2, -3}));
}
```
