---
title: "Polygon"
documentation_of: //src/geometry/Polygon.hpp
---

`Polygon<T>` は `std::vector<Point<T>>` の別名で、多角形の頂点を境界に沿って並べた列です。末尾に始点を重ねる必要はありません。頂点数を $N$ とします。

## signed_area2(p), area2(p), signed_area(p), area(p)

```cpp
Wide<T> signed_area2(const Polygon<T>& p)
Wide<T> area2(const Polygon<T>& p)
Real signed_area(const Polygon<T>& p)
Real area(const Polygon<T>& p)
```

`signed_area2(p)` と `area2(p)` はそれぞれ符号付き面積と面積の $2$ 倍を返します。整数入力では外積を `__int128_t` で加算します。

`signed_area(p)` は反時計回りで正となる符号付き面積を、`area(p)` はその絶対値を返します。

**制約**

- $0 \le N \le 10^8$
- 頂点を境界に沿った順に並べる

**計算量**

- $\Theta(N)$ 時間

## contains(p, q), is_convex(p)

```cpp
int contains(const Polygon<T>& p, Point<T> q)
bool is_convex(const Polygon<T>& p)
```

`contains(p, q)` は点 $q$ が内部なら $1$、境界なら $0$、外部なら $-1$ を返します。`is_convex(p)` は多角形が凸かを返します。

**制約**

- $0 \le N \le 10^8$
- `is_convex(p)` の入力は自己交差しない多角形（`is_simple(p)` で確かめられる）

**計算量**

- $\Theta(N)$ 時間

## is_simple(p)

```cpp
bool is_simple(const Polygon<T>& p)
```

`is_simple(p)` は多角形が自己交差しないかを返します。隣り合う辺は共有する頂点だけで接し、隣り合わない辺は端点も含めて共有点を持たないときに `true` です。頂点の向きは問いません。辺上に頂点が並ぶだけなら `true` です。次の場合は `false` を返します。

- 頂点数が $3$ 未満
- 連続する $2$ 頂点が一致する（長さ $0$ の辺がある）
- 頂点で折り返して隣り合う辺が重なる
- 同じ点を $2$ 回通る、または頂点が他の辺上にある

全ての辺の組を調べるため、デバッグ時に他の関数の前提を確かめる用途を想定しています。

**制約**

- $0 \le N \le 10^4$

**計算量**

- $\Theta(N^2)$ 時間（交差が見つかれば打ち切る）

## 使用例

```cpp
#include "src/geometry/Polygon.hpp"

int main() {
    using namespace geometry;
    Polygon<Integer> p{ {0, 0}, {4, 0}, {0, 3}};
    assert(area(p) == 6 && contains(p, Point<Integer>{1, 1}) == 1);
    assert(is_simple(p) && !is_simple(Polygon<Integer>{ {0, 0}, {2, 2}, {2, 0}, {0, 2}}));
}
```
