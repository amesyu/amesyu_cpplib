---
title: "Bit Vector (rank は O(1), select は O(log n))"
documentation_of: //src/data-structure/BitVector.hpp
---

`set(i, b)` でビットを更新した後、`build()` で集計します。`rank(r, b)` は `[0, r)` の b の個数を O(1) で、`select(k, b)` は 0 始まりで k 番目の b の位置を O(log n) で返します。該当位置がなければ n です。

## 使用例

```cpp
#include "src/data-structure/BitVector.hpp"

int main() {
    BitVector b(10);
    b.set(2);
    b.set(8);
    b.build();
    assert(b.rank(8) == 1 && b.select(1) == 8);
    assert(b.rank(4, false) == 3);
}
```
