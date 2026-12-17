---
title: "Segment Tree"
documentation_of: //src/segment-tree/SegmentTree.hpp
---

`op` に結合的な演算、`e` に単位元を返す関数を渡します。`set(p, x)` と `prod(l, r)` は O(log n)、`get(p)` と `all_prod()` は O(1) です。積は `[l, r)` の左から右に取ります。

`max_right(l, g)` は積が条件を満たす最大の右端、`min_left(r, g)` は最小の左端を探します。`g(e())` は真で、区間を伸ばすと単調に偽になることが必要です。

## 使用例

```cpp
#include "src/segment-tree/SegmentTree.hpp"

long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }

int main() {
    segtree<long long, op, e> seg(std::vector<long long>{1, 2, 4});
    seg.set(1, 3);
    assert(seg.prod(1, 3) == 7);
    assert(seg.max_right(0, [](long long s) { return s <= 4; }) == 2);
}
```
