---
title: "AuxiliaryTree"
documentation_of: //src/tree/AuxiliaryTree.hpp
---

指定した頂点を含む補助木を構築します。

## コンストラクタ

```cpp
AuxiliaryTree t(const Tree& g, int root = 0)
```

元の木で最小共通祖先を前計算します。

**制約**

- $1 \le N \le 5\times 10^6$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が 0-indexed の木

**計算量**

- 時間・空間ともに $\Theta(N\log N)$

## build(vertices)

```cpp
Result t.build(std::vector<int> vertices)
```

`build(vertices)` は指定頂点と必要な最小共通祖先を含む補助木を作ります。`vertices[i]` は元の頂点番号、`parent[i]` は補助木での親の添字、`distance[i]` は親までの辺数です。根の親は $-1$ です。

**制約**

- 指定する頂点数は $0 \le K \le 10^8$
- 各頂点番号は $0 \le v < N$

**計算量**

- 指定した頂点数を $K$ として、$\Theta(K\log K)$ 時間、追加空間は $\Theta(K)$

## 使用例

```cpp
#include "src/tree/AuxiliaryTree.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    AuxiliaryTree aux(g);
    auto t = aux.build({2, 3});
    assert(t.vertices.size() == 3 && t.vertices[0] == 1);
}
```
