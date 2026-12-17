---
title: "部分集合・上位集合のゼータ変換とメビウス変換"
documentation_of: //src/convolution/ZetaMobiusTransform.hpp
---

添字を集合のビットマスクとみなし、長さ n が 2 冪の配列を直接書き換えます。`subset_zeta_transform` は各部分集合の値を合計し、`superset_zeta_transform` は各上位集合の値を合計します。対応するメビウス変換で復元できます。各 O(n log n) です。

## 使用例

```cpp
#include "src/convolution/ZetaMobiusTransform.hpp"

int main() {
    std::vector<int> a{1, 2, 3, 4};
    subset_zeta_transform(a);
    assert(a[3] == 10);
    subset_mobius_transform(a);
    assert(a[3] == 4);
}
```
