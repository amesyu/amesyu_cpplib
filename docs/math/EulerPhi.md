---
title: "オイラーの φ 関数"
documentation_of: //src/math/EulerPhi.hpp
---

`euler_phi(n)` は 1 以上 n 以下で n と互いに素な整数の個数を O(√n) で求めます。複数の値が必要なら `euler_phi_table(n)` で n までを O(n log log n) で一括計算できます。

## 使用例

```cpp
#include "src/math/EulerPhi.hpp"

int main() {
    assert(euler_phi(12) == 4);
    auto phi = euler_phi_table(20);
    assert(phi[1] == 1 && phi[7] == 6);
}
```
