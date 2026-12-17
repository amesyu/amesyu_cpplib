---
title: "Euler Tour (部分木を半開区間 [in[v],out[v]) に変換)"
documentation_of: //src/tree/EulerTour.hpp
---

根を指定して DFS の訪問順 `order` を O(n) で作ります。既定の根は頂点 0 です。`idx(v)` は部分木の半開区間 `[in[v], out[v])` を返します。`is_ancestor(u, v)` は u と v が同じ場合も真です。

## 使用例

```cpp
#include "src/tree/EulerTour.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    EulerTour t(g);
    auto [l, r] = t.idx(1);
    assert(r - l == 3 && t.is_ancestor(1, 3));
}
```
