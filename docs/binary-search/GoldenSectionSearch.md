---
title: "黄金分割探索 (閉区間上の単峰関数の最小点)"
documentation_of: //src/binary-search/GoldenSectionSearch.hpp
---

黄金分割で単峰関数の最小点の近似値を返します。実数の閉区間を与えます。比較関数を `std::greater<>` にすると最大点を探します。既定は 100 反復で、最初の 2 回以降の関数評価は各反復 1 回です。

## 使用例

```cpp
#include "src/binary-search/GoldenSectionSearch.hpp"

int main() {
    auto x = golden_section_search(-5.0, 5.0, [](double t) { return t * t; });
    assert(std::abs(x) < 1e-8);
}
```
