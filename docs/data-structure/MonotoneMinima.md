---
title: "Monotone Minima (各行の最左の最小列が広義単調増加)"
documentation_of: //src/data-structure/MonotoneMinima.hpp
---

各行の最左の最小列が広義単調増加になる行列を扱います。`monotone_minima(h, w, better)` の `better(i, j, k)` は行 i の列 j が列 k より小さいとき真を返します。比較回数は O(h + w log(h + 1)) です。

## 使用例

```cpp
#include "src/data-structure/MonotoneMinima.hpp"

int main() {
    auto col = monotone_minima(3, 4, [](int i, int j, int k) {
        return std::abs(i - j) < std::abs(i - k);
    });
    assert(col[2] == 2);
}
```
