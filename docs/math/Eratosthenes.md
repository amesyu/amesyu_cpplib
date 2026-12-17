---
title: "Sieve of Eratosthenes (最小素因数テーブル)"
documentation_of: //src/math/Eratosthenes.hpp
---

`Eratosthenes(n)` は n 以下の最小素因数を O(n log log n) で前計算します。`isPrime(x)` は素数判定、`get(x)` は重複を含む素因数の昇順列、`primes()` は素数一覧です。

## 使用例

```cpp
#include "src/math/Eratosthenes.hpp"

int main() {
    Eratosthenes sieve(100);
    assert(sieve.isPrime(97));
    assert((sieve.get(12) == std::vector<int>{2, 2, 3}));
}
```
