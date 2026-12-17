---
title: "Dinic (最大流)"
documentation_of: //src/flow/Dinic.hpp
---

`mf_graph<Cap>` または `Dinic<Cap>` を使います。`add_edge(u, v, cap)` で非負容量の有向辺を追加します。`flow(s, t, limit)` は上限まで流せた追加流量を返します。上限を省略して最大流を求めた後、`min_cut(s)` で残余グラフの s から到達可能な頂点を取得できます。

## 使用例

```cpp
#include "src/flow/Dinic.hpp"

int main() {
    mf_graph<int> g(3);
    int id = g.add_edge(0, 1, 4);
    g.add_edge(1, 2, 3);
    assert(g.flow(0, 2) == 3);
    assert(g.get_edge(id).flow == 3);
}
```
