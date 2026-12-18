---
title: "Binomial Coefficient (二項係数, 素数 mod)"
documentation_of: //src/math/Binom.hpp
---

`Binom(n, p)` で階乗と逆階乗を前計算します。p は素数で `0 <= n < p <= 2^31 - 1` を満たす必要があります。既定値の `998244353` と `1000000007` はどちらも使えます。

`get(i, k)` は組合せ、`perm(i, k)` は順列の個数を p で割った余りを返します。i は n 以下とし、各取得は O(1) です。

## 使用例

```cpp
#include "src/math/Binom.hpp"

int main() {
    Binom b(10, 998244353);
    assert(b.get(5, 2) == 10);
    assert(b.perm(5, 2) == 20);
}
```
