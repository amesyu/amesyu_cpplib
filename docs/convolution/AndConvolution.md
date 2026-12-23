---
title: "AndConvolution"
documentation_of: //src/convolution/AndConvolution.hpp
---

## and_convolution(a, b)

```cpp
std::vector<T> and_convolution(std::vector<T> a, std::vector<T> b)
```

`(i & j) == k` を満たす組の `a[i] * b[j]` の総和を $k$ ごとに返します。

**制約**

- `a` と `b` の長さはともに $N$
- $N=0$ または $N=2^k \le 10^8$（整数 $0 \le k$）
- `T` で加減算と乗算ができる

**計算量**

- $\Theta(N\log N)$ 時間、出力を含めて $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/convolution/AndConvolution.hpp"

int main() {
    std::vector<long long> a{1, 2}, b{3, 4};
    auto c = and_convolution(a, b);
    assert(c[0] == 13 && c[1] == 8);
}
```
