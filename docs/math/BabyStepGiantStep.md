---
title: "BabyStepGiantStep"
documentation_of: //src/math/BabyStepGiantStep.hpp
---

## baby_step_giant_step

```cpp
int baby_step_giant_step(int a, int b, int M)
```

$a^x \equiv b \pmod M$ の最小の非負整数解を返します。解がなければ -1 を返します。$a$ と $M$ が互いに素でない場合も扱えます。

**制約**

- $1 \le M \le 2^{31}-1$

**計算量**

- expected $O(\sqrt M)$ 時間
- $O(\sqrt M)$ 空間

## 使用例

```cpp
#include "src/math/BabyStepGiantStep.hpp"

int main() {
    assert(baby_step_giant_step(2, 4, 7) == 2);
    assert(baby_step_giant_step(2, 3, 6) == -1);
}
```
