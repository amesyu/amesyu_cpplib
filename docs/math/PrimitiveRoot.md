---
title: "Primitive Root (原始根)"
documentation_of: //src/math/PrimitiveRoot.hpp
---

素数 p に対し `primitive_root(p)` は法 p の原始根を 1 つ返します。p − 1 を O(√p) で素因数分解し、各候補の位数が p − 1 になるか調べます。

## 使用例

```cpp
#include "src/math/PrimitiveRoot.hpp"

int main() {
    long long g = primitive_root(7);
    assert(g == 3 || g == 5);
}
```
