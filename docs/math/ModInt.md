---
title: "ModInt (コンパイル時 mod)"
documentation_of: //src/math/ModInt.hpp
---

`ModInt<m>` でコンパイル時に正の法を固定します。`x` には 0 以上 m 未満の代表元が入ります。`pow(k)` の指数は非負で、除算と `inv()` には除数が m と互いに素であることが必要です。

## 使用例

```cpp
#include "src/math/ModInt.hpp"

int main() {
    using mint = ModInt<998244353>;
    mint x = -3;
    assert(x.pow(2).x == 9);
    assert(x * x.inv() == mint(1));
}
```
