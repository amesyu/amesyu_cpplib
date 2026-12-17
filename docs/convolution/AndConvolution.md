---
title: "AND Convolution (長さは 2 冪)"
documentation_of: //src/convolution/AndConvolution.hpp
---

同じ長さ n の配列を渡し、`i & j == k` を満たす組の `a[i] * b[j]` の総和を k ごとに返します。n は 2 冪で、計算量は O(n log n) です。

## 使用例

```cpp
#include "src/convolution/AndConvolution.hpp"

int main() {
    std::vector<long long> a{1, 2}, b{3, 4};
    auto c = and_convolution(a, b);
    assert(c[0] == 13 && c[1] == 8);
}
```
