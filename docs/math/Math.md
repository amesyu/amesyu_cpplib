---
title: "Math (mod, pow, extended gcd)"
documentation_of: //src/math/Math.hpp
---

`mod(a, m)` は正の m に対する非負の剰余、`ipow(a, k)` は非負整数乗を返します。`extGcd(a, b, x, y)` は非負の a, b に対して最大公約数を返し、`a*x + b*y` がその値となる係数を書き込みます。

## 使用例

```cpp
#include "src/math/Math.hpp"

int main() {
    assert(mod(-1, 5) == 4 && ipow(3LL, 4) == 81);
    long long x, y;
    auto g = extGcd(12, 18, x, y);
    assert(g == 6 && 12 * x + 18 * y == g);
}
```
