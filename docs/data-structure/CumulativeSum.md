---
title: "Cumulative Sum (1D)"
documentation_of: //src/data-structure/CumulativeSum.hpp
---

配列を O(n) で前計算し、`prod(l, r)` で半開区間の和、`prefixsum(r)` で先頭 r 個の和を O(1) で求めます。`ring_prod(l, r)` は l > r のとき末尾から先頭に折り返します。

## 使用例

```cpp
#include "src/data-structure/CumulativeSum.hpp"

int main() {
    CumulativeSum<> s(std::vector<int>{1, 3, 5, 7});
    assert(s.prod(1, 3) == 8);
    assert(s.ring_prod(3, 1) == 8);
}
```
