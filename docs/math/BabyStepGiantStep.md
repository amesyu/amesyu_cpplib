---
title: "Baby-step Giant-step (a^x ≡ b mod m の最小の非負解, なければ -1)"
documentation_of: //src/math/BabyStepGiantStep.hpp
---

`baby_step_giant_step(a, b, m)` は a^x ≡ b (mod m) の最小の非負整数解を返します。解がなければ -1 です。m は正の int で、a と互いに素でない場合も扱えます。時間は期待 O(√m)、空間 O(√m) です。

## 使用例

```cpp
#include "src/math/BabyStepGiantStep.hpp"

int main() {
    assert(baby_step_giant_step(2, 4, 7) == 2);
    assert(baby_step_giant_step(2, 3, 6) == -1);
}
```
