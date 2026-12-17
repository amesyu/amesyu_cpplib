---
title: "木の生成 (辺リスト, 頂点ラベルはランダム)"
documentation_of: //src/random/TreeGenerator.hpp
---

正の頂点数 n を渡すと、0 始まりの頂点番号を使った n − 1 本の辺を返します。`random` は Prüfer 列による一様なラベル付き木、`star` は星、`path` はパスです。`caterpillar(n, k)` は背骨の頂点数、`complete(n, k)` は分岐数を指定します。

## 使用例

```cpp
#include "src/random/TreeGenerator.hpp"

int main() {
    TreeGenerator gen(42);
    auto edges = gen.caterpillar(10, 4);
    assert(edges.size() == 9);
}
```
