---
title: "線分・点との距離"
documentation_of: //src/geometry/Segment.hpp
---

`Segment{a, b}` は両端を含む線分です。`contains(p)` で点が線分上にあるかを判定し、`distance(s, p)` で点との最短距離を求めます。線分どうしの距離には `Intersection.hpp` も読み込んでください。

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
