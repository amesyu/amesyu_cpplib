---
title: "Fenwick Tree (Binary Indexed Tree)"
documentation_of: //src/fenwick-tree/FenwickTree.hpp
---

`FenwickTree<T>` の `add(p, x)` は一点加算、`set(p, x)` は代入、`get(r)` は先頭 r 個の和です。`ExFenwickTree<T>` の `add(l, r, x)` は区間加算です。どちらも `sum(l, r)` で半開区間の和を取得します。各操作は O(log n) です。

## 使用例

```cpp
#include "src/fenwick-tree/FenwickTree.hpp"

int main() {
    FenwickTree<long long> bit(4);
    bit.add(1, 7);
    assert(bit.sum(0, 2) == 7);
    ExFenwickTree<long long> range(4);
    range.add(1, 4, 3);
    assert(range.sum(0, 3) == 6);
}
```
