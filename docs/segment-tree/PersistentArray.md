---
title: "永続配列 (set は新しい版を返す, get / set は O(log n))"
documentation_of: //src/segment-tree/PersistentArray.hpp
---

`set(p, x)` は変更後の版を返します。以前の版も `get(p)` で参照できます。構築は O(n)、参照・更新は O(log n) で、更新ごとに O(log n) 個のノードを追加します。

## 使用例

```cpp
#include "src/segment-tree/PersistentArray.hpp"

int main() {
    PersistentArray<int> a(4, 0);
    auto b = a.set(2, 7);
    assert(a.get(2) == 0 && b.get(2) == 7);
}
```
