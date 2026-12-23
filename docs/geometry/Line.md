---
title: "Line"
documentation_of: //src/geometry/Line.hpp
---

`geometry::Line` は無限直線を表します。

## コンストラクタ

```cpp
Line l(Point a, Point b)
```

$2$ 点 $a,b$ を通る直線を作ります。

**制約**

- $2$ 点 `a`, `b` が `!equal(a, b)` を満たす

## dir(), contains(p)

```cpp
Point l.dir()
bool l.contains(Point p)
```

`dir()` は方向ベクトル $b-a$、`contains(p)` は $p$ が直線上にあるかを返します。

## parallel(a, b), orthogonal(a, b)

```cpp
bool parallel(Line a, Line b)
bool orthogonal(Line a, Line b)
```

$2$ 直線が平行か、直交するかをそれぞれ返します。

## projection(l, p), reflection(l, p)

```cpp
Point projection(Line l, Point p)
Point reflection(Line l, Point p)
```

点 $p$ の直線 $l$ への射影、直線 $l$ に関して $p$ と線対称の位置にある点をそれぞれ返します。

## distance(l, p), distance(a, b)

```cpp
Real distance(Line l, Point p)
Real distance(Line a, Line b)
```

直線と点、または $2$ 直線の最短距離を返します。

## 使用例

```cpp
#include "src/geometry/Line.hpp"

int main() {
    using namespace geometry;
    Line l({0, 0}, {1, 0});
    Point p{2, 3};
    assert(equal(projection(l, p), {2, 0}));
    assert(equal(reflection(l, p), {2, -3}));
}
```
