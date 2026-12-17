---
title: "Min-plus Convolution (片方が下に凸, または両方が上に凸)"
documentation_of: //src/convolution/MinPlusConvolution.hpp
---

`c[k] = min(a[i] + b[j])` を i + j = k の全組について求めます。`min_plus_convolution` は b の隣接差が広義単調増加の場合に使い、合計長 n に対して O(n log n) です。両列とも隣接差が広義単調減少なら `min_plus_convolution_concave` が O(n) で使えます。

## 使用例

```cpp
#include "src/convolution/MinPlusConvolution.hpp"

int main() {
    std::vector<int> a{3, 1}, b{0, 1, 4};
    auto c = min_plus_convolution(a, b);
    assert((c == std::vector<int>{3, 1, 2, 5}));
}
```
