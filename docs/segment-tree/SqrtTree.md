---
title: "Sqrt Tree (静的区間積, 構築 O(n log log n), クエリ O(1))"
documentation_of: //src/segment-tree/SqrtTree.hpp
---

静的配列から複数のブロック幅で積を前計算します。`prod(l, r)` は `[l, r)` の順序を保って積を返します。構築時間と空間は O(n log log n)、クエリは O(1) です。

## 使用例

```cpp
#include "src/segment-tree/SqrtTree.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    SqrtTree<Sum> t({2, 3, 4, 5});
    assert(t.prod(1, 4) == 12);
}
```
