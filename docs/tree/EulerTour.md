---
title: "EulerTour"
documentation_of: //src/tree/EulerTour.hpp
---

DFS の訪問順を使って部分木を区間に対応させます。

## コンストラクタ

```cpp
EulerTour t(const G& g, int root = 0)
```

根からの訪問順を `order` に格納します。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が 0-indexed の木

**計算量**

- 時間・空間ともに $\Theta(N)$

## idx(v), is_ancestor(u, v)

```cpp
std::pair<int, int> t.idx(int v)
bool t.is_ancestor(int u, int v)
```

`idx(v)` は部分木の半開区間 `[in[v], out[v])` を返します。$u$ が $v$ の祖先のとき `is_ancestor(u, v) = true` です。$u=v$ も含みます。

**制約**

- $0 \le u,v < N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/tree/EulerTour.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    EulerTour t(g);
    auto [l, r] = t.idx(1);
    assert(r - l == 3 && t.is_ancestor(1, 3));
}
```
