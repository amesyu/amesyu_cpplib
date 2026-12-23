---
title: "PrimeCount"
documentation_of: //src/math/PrimeCount.hpp
---

## prime_count(N)

```cpp
long long prime_count(long long N)
```

$N$ 以下の素数の個数 $\pi(N)$ を返します。$N < 2$ の場合は $0$ を返します。

**制約**

- $0 \le N \le 10^{16}$

**計算量**

- $\Theta(\frac{N^{3/4}}{\log N})$ 時間、$\Theta(\sqrt N)$ 空間

## 使用例

```cpp
#include "src/math/PrimeCount.hpp"

int main() {
    assert(prime_count(100) == 25);
    assert(prime_count(1000000) == 78498);
}
```
