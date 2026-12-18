---
title: "部分木の頂点積 (Euler Tour 順, 一点更新・部分木積 O(log n))"
documentation_of: //src/tree/SubtreeProduct.hpp
---

頂点番号順の初期値を渡します。`prod(v)` は v 自身を含む部分木の積を DFS の訪問順で計算します。`set(v, x)` で頂点の値を上書きできます。構築は O(n)、更新と区間積は O(log n) です。

## 使用例

```cpp
#include "src/tree/SubtreeProduct.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    SubtreeProduct<Sum> sub(g, {1, 2, 3, 4});
    sub.set(3, 8);
    assert(sub.prod(1) == 13);
}
```
