---
title: "整数の二分探索 (ok から ng に向かって最後に真となる点)"
documentation_of: //src/binary-search/BinarySearch.hpp
---

`binary_search(ok, ng, pred)` は真側の端点 ok から偽側 ng に向かって最後に真となる整数を返します。両端の大小は問いません。`max_right(l, r, pred)` は閉区間で真となる最大の整数を求めます。判定の単調性が必要です。

## 使用例

```cpp
#include "src/binary-search/BinarySearch.hpp"

int main() {
    auto pred = [](int x) { return x * x <= 50; };
    assert(binary_search(0, 10, pred) == 7);
    assert(max_right(0, 6, pred) == 6);
}
```
