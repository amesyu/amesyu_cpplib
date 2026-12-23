---
title: "Polygon"
documentation_of: //src/geometry/Polygon.hpp
---

`Polygon` は多角形の頂点を境界に沿って並べた列です。末尾に始点を重ねる必要はありません。頂点数を $N$ とします。

## signed_area(p), area(p)

```cpp
Real signed_area(const Polygon& p)
Real area(const Polygon& p)
```

`signed_area(p)` は反時計回りで正となる符号付き面積を、`area(p)` はその絶対値を返します。

**制約**

- $0 \le N \le 10^8$
- 頂点を境界に沿った順に並べる

**計算量**

- $\Theta(N)$ 時間

## contains(p, q), is_convex(p)

```cpp
int contains(const Polygon& p, Point q)
bool is_convex(const Polygon& p)
```

`contains(p, q)` は点 $q$ が内部なら $1$、境界なら $0$、外部なら $-1$ を返します。`is_convex(p)` は多角形が凸かを返します。

**制約**

- $0 \le N \le 10^8$
- `is_convex(p)` の入力は自己交差しない多角形

**計算量**

- $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/geometry/Polygon.hpp"

int main() {
    using namespace geometry;
    Polygon p{ {0, 0}, {4, 0}, {0, 3}};
    assert(area(p) == 6 && contains(p, Point{1, 1}) == 1);
}
```
