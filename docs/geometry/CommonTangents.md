---
title: "CommonTangents"
documentation_of: //src/geometry/CommonTangents.hpp
---

## common_tangents(a, b)

```cpp
std::vector<Line<Real>> common_tangents(Circle<T> a, Circle<T> b)
```

`common_tangents(a, b)` は $2$ 円の共通接線を重複なく `std::vector<Line<Real>>` で返します。両中心が直線の同じ側にある共通外接線を先に、反対側にある共通内接線を後に列挙します。

各直線 `l` の `l.a` は円 `a` 上の接点です。円 `b` 上の接点は `projection(l, b.center)` で求めます。`l.b` は直線の方向を定めるための点です。

正の半径を持つ $2$ 円の場合、位置関係によって次のように本数が変わります。

| 位置関係 | 共通外接線 | 共通内接線 | 合計 |
| --- | ---: | ---: | ---: |
| 外部で離れている | $2$ | $2$ | $4$ |
| 外接する | $2$ | $1$ | $3$ |
| $2$ 点で交わる | $2$ | $0$ | $2$ |
| 内接する | $1$ | $0$ | $1$ |
| 一方が他方の内部にあり、接しない | $0$ | $0$ | $0$ |

$2$ 円が一致すると共通接線は無数にあるため、空列を返します。整数入力では中心間距離の二乗と半径の和・差の二乗を比較します。実数入力の判定には `eps` を使います。

半径 $0$ の円は点として扱います。点がもう一方の円の外部、円周上、内部にあるときは順に $2$ 本、$1$ 本、$0$ 本です。異なる $2$ 点ならそれらを通る直線を返します。

**制約**

- $2$ 円の半径は $0 \le r_1,r_2$

**計算量**

- 時間・空間ともに $\Theta(1)$

## 使用例

```cpp
#include "src/geometry/CommonTangents.hpp"

int main() {
    using namespace geometry;
    Circle<Real> a({0, 0}, 2), b({3, 0}, 1);
    auto lines = common_tangents(a, b);
    assert(lines.size() == 3);
    for (Line<Real> l : lines) {
        Point<Real> p = l.a, q = projection(l, b.center);
        assert(a.contains(p) == 0 && b.contains(q) == 0);
    }
}
```

外接する $2$ 円の共通接線と接点を求めます。
