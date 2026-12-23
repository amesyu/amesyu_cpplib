---
title: "Intersection"
documentation_of: //src/geometry/Intersection.hpp
---

円は円周を指します。整数入力では交差の有無と交点数を整数演算で判定し、交点座標を `Point<Real>` で返します。

## intersects(a, b), intersection(a, b)

```cpp
bool intersects(A a, B b)
std::vector<Point<Real>> intersection(A a, B b)
```

`intersects(a, b)` は交差するかを、`intersection(a, b)` は交点列を返します。線分が重なる場合や直線上にある場合は、共通部分の両端を座標の辞書順に返します。接点は $1$ 点だけ返します。同一直線や一致する正半径の円は交点が無数にあるため、`intersects(a, b) = true` となり、交点列は空になります。

**制約**

- `A` と `B` は `Circle<T>` / `Line<T>` / `Segment<T>` のいずれか
- 座標型 `T` をそろえ、異なる図形を組み合わせる場合はこの順に渡す
- 整数の円と直線・線分では、半径の二乗と方向ベクトルの長さの二乗の積、および外積の二乗が `__int128_t` に収まること

## distance(s, t)

```cpp
Real distance(Segment<T> s, Segment<T> t)
```

$2$ 線分の最短距離を返します。

## 使用例

```cpp
#include "src/geometry/Intersection.hpp"

int main() {
    using namespace geometry;
    Circle<Integer> c({0, 0}, 2);
    Line<Integer> l({2, -1}, {2, 1});
    auto points = intersection(c, l);
    assert(points.size() == 1 && equal(points[0], {2, 0}));
    assert(intersects(c, c) && intersection(c, c).empty());
}
```
