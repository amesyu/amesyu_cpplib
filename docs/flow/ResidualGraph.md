---
title: "ResidualGraph"
documentation_of: //src/flow/ResidualGraph.hpp
---

Dinic と Ford–Fulkerson が共有する残余グラフです。通常は派生クラスから使います。`add_edge` の戻り値を `get_edge(i)` に渡すと、元の容量と現在の流量を取得できます。`change_edge(i, cap, flow)` では容量制約とグラフ全体の流量保存を呼び出し側で保ってください。

## 使用例

```cpp
#include "src/flow/ResidualGraph.hpp"

int main() {
    flow_internal::residual_graph<int> g(2);
    int id = g.add_edge(0, 1, 4);
    g.change_edge(id, 6, 2);
    assert(g.get_edge(id).cap == 6 && g.get_edge(id).flow == 2);
}
```
