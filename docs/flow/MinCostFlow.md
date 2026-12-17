---
title: "Min Cost Flow (非負コスト, flow / slope の呼び出しは合計 1 回)"
documentation_of: //src/flow/MinCostFlow.hpp
---

`mcf_graph<Cap, Cost>` に `add_edge(u, v, cap, cost)` で非負容量・非負単価の有向辺を追加します。`flow(s, t, limit)` は上限までの流量と最小費用を返します。`slope` は流量と費用の折れ線の頂点列を返します。1 つのグラフで `flow` と `slope` の呼び出しは合計 1 回です。

## 使用例

```cpp
#include "src/flow/MinCostFlow.hpp"

int main() {
    mcf_graph<int, long long> g(2);
    g.add_edge(0, 1, 2, 3);
    g.add_edge(0, 1, 4, 5);
    auto [flow, cost] = g.flow(0, 1, 3);
    assert(flow == 3 && cost == 11);
}
```
