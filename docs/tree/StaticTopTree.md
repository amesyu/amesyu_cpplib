---
title: "StaticTopTree"
documentation_of: //src/tree/StaticTopTree.hpp
---

木の構造を固定し、頂点の値を変更しながら木 DP を計算します。DP の各演算 $1$ 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
StaticTopTree<DP> t(const G& g, DP dp, int root = 0)
```

`vertex(v)` と `add_vertex(v, x)` で頂点を Path にし、`add_edge(p)` で枝の情報 Point に変換します。`rake(x, y)` は兄弟を可換かつ結合的に併合し、`compress(x, y)` はパスを上から下の順に結合します。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が 0-indexed の木
- `rake(x, y)` は結合則と交換則を満たす
- `compress(x, y)` は結合則を満たす

**計算量**

- $O(N\log N+CN)$ 時間、$\Theta(N)$ 空間

## update(v)

```cpp
void t.update(int v)
```

頂点 $v$ の値を変更した後に、その変更を木 DP に反映します。

**制約**

- $0 \le v < N$

**計算量**

- $O(C\log N)$ 時間

## all_prod()

```cpp
const Path& t.all_prod()
```

根の `Path` を参照で返します。

**計算量**

- $\Theta(1)$ 時間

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

例では全頂点の和を管理します。
