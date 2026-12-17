---
title: "Coordinate Compression (座標圧縮)"
documentation_of: //src/data-structure/CompressHelper.hpp
---

構築時に値を昇順に並べて重複を除きます。`get(x)` は x 以上の最初の値の添字を O(log n) で返します。該当する値がないときは `size()` です。`teg(k)` で元の値を復元できます。

## 使用例

```cpp
#include "src/data-structure/CompressHelper.hpp"

int main() {
    CompressHelper<int> xs({30, -2, 30, 8});
    assert(xs.size() == 3);
    assert(xs.get(9) == 2 && xs.teg(2) == 30);
}
```
