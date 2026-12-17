---
title: "行列 (加算・乗算とそれぞれの単位元を指定できる半環)"
documentation_of: //src/math/Matrix.hpp
---

`Matrix<T>(h, w)` は h 行 w 列の零行列です。添字は `a[行][列]` の順です。正方行列の `pow(k)` は二乗法で計算し、0 乗は単位行列です。n 次行列の積は O(n³) です。`Matrix<T, add, mul, zero, one>` で半環の演算と単位元も指定できます。

## 使用例

```cpp
#include "src/math/Matrix.hpp"

int main() {
    Matrix<long long> a({ {1, 1}, {1, 0}});
    assert(a.pow(10)[0][1] == 55);
}
```
