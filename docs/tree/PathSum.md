---
title: "木の頂点和 (Euler Tour + Fenwick Tree, 更新・パス和 O(log n))"
documentation_of: //src/tree/PathSum.hpp
---

頂点番号順の初期値を渡します。`add(v, x)` は加算、`set(v, x)` は代入です。`sum(u, v)` では両端を含むパス上の頂点和、`root_sum(v)` では根からの頂点和を得ます。更新と取得は O(log n) です。

## 使用例

```cpp
#include "src/tree/PathSum.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    PathSum<long long> sum(g, {1, 2, 3, 4});
    sum.add(1, 10);
    assert(sum.sum(2, 3) == 19);
}
```
