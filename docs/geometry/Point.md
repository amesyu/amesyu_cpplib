---
title: "Point"
documentation_of: //src/geometry/Point.hpp
---

`geometry::Point<T>` は座標型 `T` の点・ベクトルです。整数座標には `Integer`（`long long`）、実数座標には `Real`（`long double`）を使います。既定の型は `Integer` です。

## コンストラクタ

```cpp
Point<T> p(T x, T y)
Point<Real> q = p
```

引数を省略すると原点になります。`Point<Integer>` から `Point<Real>` に暗黙変換できます。逆方向の変換はできません。

整数点どうしの加減算と整数倍の結果は `Point<Integer>`、実数倍と除算の結果は `Point<Real>` です。除数が整数でも小数部分を保持します。

**制約**

- 座標とその加減算・整数倍は `Integer` に収まること
- 内積・外積・長さの二乗は積を取る前に `Wide<T>` に広げます。`Wide<Integer>` は `__int128_t`、`Wide<Real>` は `Real` です。途中の計算結果もこの型に収まること

## dot(a, b), cross(a, b), cross(a, b, c)

```cpp
Wide<T> dot(Point<T> a, Point<T> b)
Wide<T> cross(Point<T> a, Point<T> b)
Wide<T> cross(Point<T> a, Point<T> b, Point<T> c)
```

`dot(a, b)` は内積、`cross(a, b)` は外積の符号付きの大きさを返します。`cross(a, b, c)` では $b-a$ と $c-a$ の外積を取ります。

## norm2(a), length(a), distance(a, b)

```cpp
Wide<T> norm2(Point<T> a)
Real length(Point<T> a)
Real distance(Point<T> a, Point<T> b)
```

ベクトルの長さの二乗、長さ、$2$ 点間の距離をそれぞれ返します。

## equal(a, b), ccw(a, b, c)

```cpp
bool equal(Point<T> a, Point<T> b)
int ccw(Point<T> a, Point<T> b, Point<T> c)
```

整数座標では `equal(a, b)` は座標の完全一致を、実数座標では距離が `eps` 以下かを判定します。`ccw(a, b, c)` は $3$ 点が反時計回りなら $1$、時計回りなら $-1$、同一直線上なら $0$ を返します。

## perpendicular(a), rotate(a, rad)

```cpp
Point<T> perpendicular(Point<T> a)
Point<Real> rotate(Point<T> a, Real rad)
```

原点を中心に反時計回りに回転させた点を返します。回転角は `perpendicular(a)` では $90$ 度、`rotate(a, rad)` では `rad` ラジアンです。

## 使用例

```cpp
#include "src/geometry/Point.hpp"

int main() {
    using namespace geometry;
    Point<Integer> a{0, 0}, b{3, 0}, c{3, 4};
    assert(ccw(a, b, c) == 1);
    assert(distance(a, c) == 5);
    Point<Real> p = b;
    assert(equal(p, {3, 0}));
    assert(equal((a + c) / 2, {1.5L, 2}));
}
```
