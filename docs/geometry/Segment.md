---
title: "Segment"
documentation_of: //src/geometry/Segment.hpp
---

`Segment{a, b}` は両端を含む線分です。

## contains, distance

```cpp
bool s.contains(Point p)
Real distance(Segment s, Point p)
```

`contains` は点が線分上にあるか、`distance` は線分と点の最短距離を返します。線分どうしの距離には [Intersection](Intersection.hpp.html) も読み込みます。

## 使用例

```cpp
#include "src/geometry/Segment.hpp"

int main() {
    using namespace geometry;
    Segment s{ {0, 0}, {3, 0}};
    assert(s.contains({3, 0}));
    assert(distance(s, Point{6, 4}) == 5);
}
```
