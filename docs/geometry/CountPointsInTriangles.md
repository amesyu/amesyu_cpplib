---
title: "CountPointsInTriangles"
documentation_of: //src/geometry/CountPointsInTriangles.hpp
---

`CountPointsInTriangles counter(a, b)` で頂点候補 `a` と数える点列 `b` を前計算します。
`counter.query(i, j, k, include_boundary = false)` は `a[i], a[j], a[k]` を頂点とする三角形に含まれる `b` の点数を返します。添字は 0 始まりで、頂点の順序は任意です。同じ座標に複数の点があれば、それぞれを数えます。

| 第 4 引数 | 三角形 | 3 頂点が一直線上 | 3 頂点がすべて同じ |
| --- | --- | --- | --- |
| `false` (既定) | 内部のみ | 0 | 0 |
| `true` | 内部、辺上、頂点上 | 両端を含む線分上 | その座標と一致する点 |

頂点候補が n 個、数える点が m 個のとき、前計算は O(n(n+m) log(m+2)) 時間、メモリは O(n²+m)、クエリは O(1) 時間です。各頂点を基準に、辞書順で右側にある点を偏角順に並べ、Fenwick Tree で各辺より下の点数と辺上の点数を求めます。境界の判定には外積を 0 と直接比較するため、整数座標での利用を想定しています。

## 使用例

```cpp
#include "src/geometry/CountPointsInTriangles.hpp"

int main() {
    using namespace geometry;
    std::vector<Point> a{ {0, 0}, {4, 0}, {0, 4} };
    std::vector<Point> b{ {1, 1}, {2, 2}, {0, 0}, {3, 3} };
    CountPointsInTriangles counter(a, b);
    assert(counter.query(0, 1, 2) == 1);
    assert(counter.query(0, 1, 2, true) == 3);
}
```

[Library Checker の問題文](https://judge.yosupo.jp/problem/count_points_in_triangle) と [辺ごとの前計算の解説](https://maspypy.com/library-checker-count-points-in-triangles)
