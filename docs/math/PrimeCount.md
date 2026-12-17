---
title: "素数計数関数 π(n) (商ごとの篩, 空間 O(√n))"
documentation_of: //src/math/PrimeCount.hpp
---

`prime_count(n)` は n 以下の素数の個数 π(n) を返します。整数除算 `n / i` が取る異なる値を列挙して篩にかけます。使用空間は O(√n) で、n が 2 未満なら 0 です。

## 使用例

```cpp
#include "src/math/PrimeCount.hpp"

int main() {
    assert(prime_count(100) == 25);
    assert(prime_count(1000000) == 78498);
}
```
