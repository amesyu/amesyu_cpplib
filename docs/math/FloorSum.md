---
title: "Floor Sum"
documentation_of: //src/math/FloorSum.hpp
---

`floor_sum(n, m, a, b)` は i が 0 以上 n 未満の範囲で `floor((a*i + b) / m)` を合計します。n, a, b は非負、m は正です。再帰の深さは O(log(m + 1)) で、途中の積が収まる型を使います。

## 使用例

```cpp
#include "src/math/FloorSum.hpp"

int main() {
    // 0 + 1 + 1 + 2
    assert(floor_sum<long long>(4, 3, 2, 1) == 4);
}
```
