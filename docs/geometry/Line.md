---
title: "直線・射影・反射"
documentation_of: //src/geometry/Line.hpp
---

異なる 2 点から無限直線を作ります。`projection(l, p)` は点 p の直線 l への射影、`reflection(l, p)` は線対称の位置にある点です。`parallel` と `orthogonal` で平行・直交を判定できます。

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
