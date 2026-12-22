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

`parent[v]` は親の頂点番号 (根では -1)、`depth[v]` は根からの辺数です。`in[v]` は従来と同じく、辺を往復するオイラーツアーで頂点 $v$ を最初に訪れる位置を 0 始まりで表します。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が $0$ から $N-1$ までの木

**計算量**

- 時間・空間ともに $\Theta(N\log N)$

Sparse Table の第 $j$ 段には、長さ $2^j$ の区間に対応する `int` が $N-2^j$ 個あります。`int` が 4 バイトの環境では、表だけで $N=5\times 10^5$ のとき約 36 MB、$N=10^8$ のとき約 10.3 GB 必要です。入力の木や頂点ごとの配列にも別途メモリを使います。

## get, dist

```cpp
int lca.get(int u, int v) const
int lca.dist(int u, int v) const
```

最小共通祖先とパスの辺数をそれぞれ返します。

**制約**

- $0 \le u,v < N$

**計算量**

- $\Theta(1)$ 時間

## 仕組み

DFS で頂点を初めて訪れる順に $0$ から番号を付けます。頂点 $v$ の番号は $(\mathrm{in}[v]+\mathrm{depth}[v])/2$ です。根を除く各頂点について、その親の DFS 番号を訪問順に並べた長さ $N-1$ の列を作ります。

異なる 2 頂点の DFS 番号を $l < r$ とすると、この列の半開区間 $[l,r)$ の最小値が最小共通祖先の DFS 番号です。最小値は区間が重なっても変わらないので、Sparse Table に整数だけを保存し、2 区間の最小値から答えを求めます。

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
