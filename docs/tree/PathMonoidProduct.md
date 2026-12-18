---
title: "パス上のモノイド積 (HLD + セグメント木, 非可換対応, O(log² n))"
documentation_of: //src/tree/PathMonoidProduct.hpp
---

`prod(u, v)` は u から v に進む順で両端を含めて積を計算します。非可換な演算も使えます。`prod(u, v, false)` は最小共通祖先を除くので、辺の値を子側に置いた場合に使えます。構築で隣接リストの順序が変わります。演算が定数時間なら `set` は O(log n)、パス積は O(log² n) です。

## 使用例

```cpp
#include "src/tree/PathMonoidProduct.hpp"

struct Concat {
    using S = std::string;
    static S op(const S& a, const S& b) { return a + b; }
    static S e() { return {}; }
};

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    PathMonoidProduct<Concat> path(g, {"a", "b", "c", "d"});
    assert(path.prod(2, 3) == "cbd");
    assert(path.prod(3, 2) == "dbc");
}
```
