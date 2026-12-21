---
title: "LowestCommonAncestor"
documentation_of: //src/tree/LowestCommonAncestor.hpp
---

根付き木の最小共通祖先を求めます。

## コンストラクタ

```cpp
LowestCommonAncestor lca(const Tree& tree, int root = 0)
```

`root` を根とする木で最小共通祖先を前計算します。

**制約**

- $1 \le N \le 2^{29}-1$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が $0$ から $N-1$ までの木

**計算量**

- 時間・空間ともに $\Theta(N\log N)$

## get, dist

```cpp
int lca.get(int u, int v)
int lca.dist(int u, int v)
```

最小共通祖先とパスの辺数をそれぞれ返します。

**制約**

- $0 \le u,v < N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/tree/LowestCommonAncestor.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    LowestCommonAncestor lca(g);
    assert(lca.get(2, 3) == 1 && lca.dist(2, 3) == 2);
}
```
