---
title: "Segment"
documentation_of: //src/geometry/Segment.hpp
---

`Segment<T>{a, b}` は両端を含む線分です。

## contains(p), distance(s, p)

```cpp
bool s.contains(Point<T> p)
Real distance(Segment<T> s, Point<T> p)
```

`contains(p)` は点が線分上にあるかどうかを、`distance(s, p)` は線分と点の最短距離を返します。線分どうしの最短距離を求める関数は [Intersection](Intersection.hpp.html) で定義しています。

## 使用例

```cpp
#include "src/geometry/Segment.hpp"

int main() {
    using namespace geometry;
    Segment<Integer> s{ {0, 0}, {3, 0}};
    assert(s.contains({3, 0}));
    assert(distance(s, Point<Integer>{6, 4}) == 5);
}
```
