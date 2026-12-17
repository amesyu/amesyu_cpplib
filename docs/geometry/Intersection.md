---
title: "直線・線分・円周の交差判定と交点"
documentation_of: //src/geometry/Intersection.hpp
---

`intersects(a, b)` で交差を判定し、`intersection(a, b)` で交点列を取得します。異なる種類を組み合わせるときは円、直線、線分の順に渡します。円は円周を指します。

重なる線分は共通部分の両端を返し、接点は 1 点だけ返します。同一直線や一致する正半径の円は交点が無数にあるため、交差判定が真で交点列は空になります。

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
