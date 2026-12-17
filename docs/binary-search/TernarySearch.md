---
title: "三分探索 (閉区間上の単峰関数の最小点)"
documentation_of: //src/binary-search/TernarySearch.hpp
---

閉区間で単峰関数の最小点を探します。整数では隣接する 2 点を比較して二分探索し、実数では三分探索を行います。最大点は第 4 引数に `std::greater<>` を渡して求めます。

## 使用例

```cpp
#include "src/binary-search/TernarySearch.hpp"

int main() {
    int x = ternary_search(-10, 10, [](int t) { return (t - 3) * (t - 3); });
    assert(x == 3);
}
```
