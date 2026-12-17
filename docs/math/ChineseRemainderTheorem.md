---
title: "Chinese Remainder Theorem (中国剰余定理)"
documentation_of: //src/math/ChineseRemainderTheorem.hpp
---

`ChineseRem(b, m)` はすべての i で x ≡ b[i] (mod m[i]) を満たす解を `{最小非負解, 法の最小公倍数}` で返します。法は正で、互いに素でなくても構いません。解がなければ `{0, -1}` です。途中の積も `long long` に収まる必要があります。

## 使用例

```cpp
#include "src/math/ChineseRemainderTheorem.hpp"

int main() {
    auto [x, mod] = ChineseRem({2, 3}, {3, 5});
    assert(x == 8 && mod == 15);
}
```
