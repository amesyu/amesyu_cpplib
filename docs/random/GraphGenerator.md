---
title: "単純グラフ生成 (無向, 木, DAG, 二部, 平面)"
documentation_of: //src/random/GraphGenerator.hpp
---

多重辺と自己ループのないグラフの辺リストを返します。`random(n, m)` は無向、`dag(n, m)` は有向非巡回、`bipartite(l, r, m)` は頂点番号を左右に分けた二部グラフです。`planar(n, m)` は三角形を分割してから辺を選ぶため一様分布ではありません。

## 使用例

```cpp
#include "src/random/GraphGenerator.hpp"

int main() {
    GraphGenerator gen(42);
    auto edges = gen.dag(10, 15);
    assert(edges.size() == 15);
}
```
