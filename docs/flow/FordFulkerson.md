---
title: "Ford-Fulkerson (整数容量, O(F (V+E)))"
documentation_of: //src/flow/FordFulkerson.hpp
---

非負の整数容量を指定します。`flow(s, t)` は増加路を DFS で探して追加流量を返します。最大流量を F として O((F + 1)(V + E)) なので、流量が小さい問題向けです。

## 使用例

```cpp
#include "src/flow/FordFulkerson.hpp"

int main() {
    FordFulkerson<int> g(2);
    g.add_edge(0, 1, 5);
    assert(g.flow(0, 1, 2) == 2);
    assert(g.flow(0, 1) == 3);
}
```
