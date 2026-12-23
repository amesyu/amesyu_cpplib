---
title: "ArgSort"
documentation_of: //src/geometry/ArgSort.hpp
---

## arg_sort(p, origin)

```cpp
void arg_sort(std::vector<Point<T>>& p, Point<T> origin = {})
```

`arg_sort(p, origin = {})` は点列 `p` を基準点 `origin` から見た偏角の昇順にその場で並べ替えます。基準点の既定値は原点です。

偏角の範囲は $(-\pi, \pi]$ で、負の $x$ 軸上の点が最後に来ます。基準点自身の偏角は $0$ とし、同じ偏角の点は基準点に近い順に並べます。

**制約**

- 点数は $0 \le N \le 10^8$
- 空の点列や重複点を許す

**計算量**

- 点数を $N$ として $\Theta(N\log N)$ 時間

## 使用例

```cpp
#include "src/geometry/ArgSort.hpp"

int main() {
    using namespace geometry;
    std::vector<Point<Integer>> p{ {-1, 0}, {2, 0}, {0, -1}, {0, 0}, {0, 1} };
    arg_sort(p);
    assert((p == std::vector<Point<Integer>>{ {0, -1}, {0, 0}, {2, 0}, {0, 1}, {-1, 0} }));
}
```

## 参考

- [Library Checker の問題文](https://judge.yosupo.jp/problem/sort_points_by_argument)
