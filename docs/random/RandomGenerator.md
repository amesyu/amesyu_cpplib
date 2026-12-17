---
title: "Xorshift64 (シード指定可, 乱数区間は [l,r))"
documentation_of: //src/random/RandomGenerator.hpp
---

0 以外のシードから再現可能な乱数列を生成します。`uniform(l, r)` は半開区間内の整数 (`char` や `bool` を含む任意の整数型)、`permutation(n)` は 0 から n − 1 のランダムな順列を返します。

## 使用例

```cpp
#include "src/random/RandomGenerator.hpp"

int main() {
    RandomGenerator rng(42);
    int x = rng.uniform(1, 7);
    assert(1 <= x && x <= 6);
    auto p = rng.permutation(10);
    assert(p.size() == 10);
}
```
