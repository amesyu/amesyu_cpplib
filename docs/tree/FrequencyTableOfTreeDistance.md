---
title: "木の距離頻度表 (重心分解 + 畳み込み, O(n log² n))"
documentation_of: //src/tree/FrequencyTableOfTreeDistance.hpp
---

無向木の各距離 d について、距離が d の異なる 2 頂点の組数を `ans[d]` に格納します。順序は区別せず、`ans[0]` は 0 です。重心分解と畳み込みを使い、時間 O(n log² n) です。

## 使用例

```cpp
#include "src/tree/FrequencyTableOfTreeDistance.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    auto freq = frequency_table_of_tree_distance(g);
    assert(freq[1] == 3 && freq[2] == 3);
}
```
