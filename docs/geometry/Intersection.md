---
title: "Intersection"
documentation_of: //src/geometry/Intersection.hpp
---

円は円周を指します。

## intersects(a, b), intersection(a, b)

```cpp
bool intersects(A a, B b)
std::vector<Point> intersection(A a, B b)
```

`intersects(a, b)` は交差するかを、`intersection(a, b)` は交点列を返します。重なる線分は共通部分の両端を返し、接点は $1$ 点だけ返します。同一直線や一致する正半径の円は交点が無数にあるため、`intersects(a, b) = true` となり、交点列は空になります。

**制約**

- `A` と `B` は `Circle` / `Line` / `Segment` のいずれか
- 異なる型を組み合わせる場合はこの順に渡す

## distance(s, t)

```cpp
Real distance(Segment s, Segment t)
```

$2$ 線分の最短距離を返します。

## 使用例

```cpp
#include "src/geometry/Intersection.hpp"

int main() {
    using namespace geometry;
    Circle c({0, 0}, 2);
    Line l({2, -1}, {2, 1});
    auto points = intersection(c, l);
    assert(points.size() == 1 && equal(points[0], {2, 0}));
    assert(intersects(c, c) && intersection(c, c).empty());
}
```
