---
title: "Disjoint Sparse Table"
documentation_of: //src/segment-tree/DisjointSparseTable.hpp
---

更新しない配列で `prod(l, r)` により `[l, r)` の積を O(1) で取得します。構築時間と空間は O(n log n) です。結合則と単位元があれば、和のように冪等でない演算にも使えます。

## 使用例

```cpp
#include "src/segment-tree/DisjointSparseTable.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    DisjointSparseTable<Sum> table(std::vector<long long>{2, 3, 4});
    assert(table.prod(1, 3) == 7);
}
```
