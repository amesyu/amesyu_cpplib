---
title: "偏角ソート (O(n log n))"
documentation_of: //src/geometry/ArgSort.hpp
---

`arg_sort(p, origin = {})` は点列 `p` を基準点 `origin` から見た偏角の昇順にその場で並べ替えます。基準点の既定値は原点です。

偏角の範囲は $(-\pi, \pi]$ で、負の x 軸上の点が最後に来ます。基準点自身の偏角は 0 とし、同じ偏角の点は基準点に近い順に並べます。比較には外積を使い、許容誤差は設けません。

## 使用例

```cpp
#include "src/geometry/ArgSort.hpp"

int main() {
    using namespace geometry;
    std::vector<Point> p{ {-1, 0}, {2, 0}, {0, -1}, {0, 0}, {0, 1} };
    arg_sort(p);
    assert((p == std::vector<Point>{ {0, -1}, {0, 0}, {2, 0}, {0, 1}, {-1, 0} }));
}
```

[Library Checker での問題文](https://judge.yosupo.jp/problem/sort_points_by_argument)
