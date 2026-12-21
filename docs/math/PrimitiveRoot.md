---
title: "PrimitiveRoot"
documentation_of: //src/math/PrimitiveRoot.hpp
---

## primitive_root

```cpp
long long primitive_root(long long P)
```

法 $P$ の原始根を 1 つ返します。

**制約**

- $2 \le P \le 2^{63}-1$
- $P$ は素数

**計算量**

- $P-1$ の異なる素因数の個数を $D$、調べる候補の個数を $K$ とすると $O(\sqrt P+KD\log P)$ 時間

## 使用例

```cpp
#include "src/math/PrimitiveRoot.hpp"

int main() {
    long long g = primitive_root(7);
    assert(g == 3 || g == 5);
}
```
