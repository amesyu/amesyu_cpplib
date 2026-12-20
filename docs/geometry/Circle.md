---
title: "Circle"
documentation_of: //src/geometry/Circle.hpp
---

中心と非負の半径を指定します。`area()` は面積、`contains(p)` は点 p が内部なら 1、円周上なら 0、外部なら -1 を返します。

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
