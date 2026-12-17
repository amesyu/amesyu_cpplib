---
title: "Cartesian Tree (最小値が根)"
documentation_of: //src/tree/CartesianTree.hpp
---

非空の配列から最小値を根とする二分木を O(n) で作ります。中間順の走査が元の配列順に一致します。`par`、`left`、`right` は親、左の子、右の子の添字で、存在しないときは -1 です。

## 使用例

```cpp
#include "src/tree/CartesianTree.hpp"

int main() {
    CartesianTree<int> t({3, 1, 4});
    assert(t.root == 1 && t.left[1] == 0 && t.right[1] == 2);
}
```
