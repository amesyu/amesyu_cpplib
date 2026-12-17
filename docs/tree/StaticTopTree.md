---
title: "Static Top Tree (木 DP の一点変更・全体再計算 O(log n))"
documentation_of: //src/tree/StaticTopTree.hpp
---

木の構造を固定し、頂点の値を変更した後に `update(v)` で木 DP の結果を更新します。`all_prod()` は根の Path を返します。各演算が定数時間なら 1 点の変更は O(log n) です。

`vertex` と `add_vertex` で頂点を Path にし、`add_edge` で枝の情報 Point に変換します。`rake` は兄弟を可換かつ結合的に併合し、`compress` はパスを上から下の順に結合します。例では全頂点の和を管理します。

## 使用例

```cpp
#include "src/tree/StaticTopTree.hpp"

struct DP {
    using Path = int;
    using Point = int;
    std::vector<int>& a;
    Path vertex(int v) { return a[v]; }
    Path add_vertex(int v, Point x) { return a[v] + x; }
    Point add_edge(Path p) { return p; }
    Point rake(Point x, Point y) { return x + y; }
    Path compress(Path x, Path y) { return x + y; }
};

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    std::vector<int> a{1, 2, 3, 4};
    StaticTopTree t(g, DP{a});
    a[1] = 7;
    t.update(1);
    assert(t.all_prod() == 15);
}
```
