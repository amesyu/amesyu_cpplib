---
title: "XOR Convolution (Walsh-Hadamard 変換)"
documentation_of: //src/convolution/XorConvolution.hpp
---

同じ長さ n の配列を渡し、`i ^ j == k` を満たす組の `a[i] * b[j]` の総和を k ごとに返します。n は 2 冪で、計算量は O(n log n) です。逆変換では n で割るため、整数なら途中の積と和が収まる型、剰余なら n が可逆な法を選びます。

## 使用例

```cpp
#include "src/convolution/XorConvolution.hpp"

int main() {
    std::vector<long long> a{1, 2}, b{3, 4};
    auto c = xor_convolution(a, b);
    assert(c[0] == 11 && c[1] == 10);
}
```
