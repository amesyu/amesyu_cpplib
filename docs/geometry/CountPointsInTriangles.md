---
title: "CountPointsInTriangles"
documentation_of: //src/geometry/CountPointsInTriangles.hpp
---

頂点候補 `a` から選んだ $3$ 点が作る三角形に、点列 `b` の点がいくつ含まれるかを求めます。

## コンストラクタ

```cpp
CountPointsInTriangles<T> counter(const std::vector<Point<T>>& a, std::vector<Point<T>> b)
```

頂点候補 `a` と、数える点の列 `b` を登録します。

**制約**

- 頂点候補 `a` の長さは $0 \le N \le 10^4$
- 数える点の列 `b` の長さは $0 \le M \le 10^8$
- 座標と外積を正確に表現できる

**計算量**

- $O(N(N+M)\log M)$ 時間
- $\Theta(N^2+M)$ 空間

## query(i, j, k, include_boundary)

```cpp
int counter.query(int i, int j, int k, bool include_boundary = false)
```

`counter.query(i, j, k, include_boundary = false)` は `a[i], a[j], a[k]` を頂点とする三角形に含まれる `b` の点数を返します。添字は 0-indexed で、頂点の順序は任意です。同じ座標に複数の点があれば、それぞれを数えます。

| 第 $4$ 引数 | 三角形 | $3$ 頂点が一直線上 | $3$ 頂点がすべて同じ |
| --- | --- | --- | --- |
| `false`（既定） | 内部のみ | $0$ | $0$ |
| `true` | 内部、辺上、頂点上 | 両端を含む線分上 | その座標と一致する点 |

**制約**

- 頂点候補数を $N$ として $0 \le i,j,k < N$
- 同じ添字を複数回指定できる

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/geometry/CountPointsInTriangles.hpp"

int main() {
    using namespace geometry;
    std::vector<Point<Integer>> a{ {0, 0}, {4, 0}, {0, 4} };
    std::vector<Point<Integer>> b{ {1, 1}, {2, 2}, {0, 0}, {3, 3} };
    CountPointsInTriangles<Integer> counter(a, b);
    assert(counter.query(0, 1, 2) == 1);
    assert(counter.query(0, 1, 2, true) == 3);
}
```

## 参考

- [Library Checker の問題文](https://judge.yosupo.jp/problem/count_points_in_triangle)
- [maspy による辺ごとの前計算の解説](https://maspypy.com/library-checker-count-points-in-triangles)
