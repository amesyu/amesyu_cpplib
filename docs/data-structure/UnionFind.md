---
title: "Union Find"
documentation_of: //src/data-structure/UnionFind.hpp
---

`unite(x, y)` は異なる成分を併合したときに真を返します。`find(x)` で代表元、`same(x, y)` で連結性、`size(x)` で成分の頂点数を取得できます。各操作は償却 O(α(n)) です。

## 使用例

```cpp
#include "src/data-structure/UnionFind.hpp"

int main() {
    UnionFind uf(4);
    uf.unite(0, 2);
    assert(uf.same(2, 0) && uf.size(2) == 2);
}
```
