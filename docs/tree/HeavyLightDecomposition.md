---
title: "HeavyLightDecomposition"
documentation_of: //src/tree/HeavyLightDecomposition.hpp
---

木をパスに分解し、各頂点を `down[v]` の位置に割り当てます。`f(l, r)` $1$ 回の時間の上限を $F$ とします。

## コンストラクタ

```cpp
HeavyLightDecomposition<G> hld(G& g, int root = 0)
```

構築時に隣接リストを並べ替え、部分木の頂点数が最大の子を先頭に置きます。構築には再帰を使わないため、深い木でもコールスタックの使用量は一定です。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が 0-indexed の木
- 構築中に隣接リストを並べ替えてよい

**計算量**

- 時間・空間ともに $\Theta(N)$

## idx(v)

```cpp
std::pair<int, int> hld.idx(int v) const
```

部分木に対応する半開区間 `[down[v], up[v])` を返します。

**制約**

- $0 \le v < N$

**計算量**

- $\Theta(1)$ 時間

## lca(u, v), dist(u, v)

```cpp
int hld.lca(int u, int v) const
int hld.dist(int u, int v) const
```

最小共通祖先とパスの辺数をそれぞれ返します。

**制約**

- $0 \le u,v < N$

**計算量**

- $O(\log N)$ 時間

## path_query(u, v, vertex, f), path_noncommutative_query(u, v, vertex, f)

```cpp
void hld.path_query(int u, int v, bool vertex, const F& f) const
void hld.path_noncommutative_query(int u, int v, bool vertex, const F& f) const
```

`path_query(u, v, vertex, f)` でパスを $O(\log N)$ 個の半開区間に分解し、各区間で `f(l, r)` を呼びます。頂点には `down[v]` の位置を割り当てます。辺を扱う場合は値を子側に置き `vertex=false` を指定します。

`path_noncommutative_query(u, v, vertex, f)` は、逆向きの区間では $l > r$ となるように `f(l, r)` を呼びます。

**制約**

- $0 \le u,v < N$

**計算量**

- $O(F\log N)$ 時間。各区間の処理が $O(\log N)$ 時間の場合は全体で $O(\log^2 N)$ 時間

## subtree_query(u, vertex, f)

```cpp
void hld.subtree_query(int u, bool vertex, const F& f) const
```

頂点 $u$ の部分木に対応する区間で `f(l, r)` を $1$ 回呼びます。`vertex=false` では $u$ 自身を除きます。

**制約**

- $0 \le u < N$

**計算量**

- $O(F)$ 時間

## 使用例

```cpp
#include "src/tree/HeavyLightDecomposition.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    const HeavyLightDecomposition hld(g);
    assert(hld.lca(2, 3) == 1 && hld.dist(2, 3) == 2);
    int count = 0;
    hld.path_query(2, 3, true, [&](int l, int r) { count += r - l; });
    assert(count == 3);
}
```

## 参考

- [NyaanNyaan/library の Heavy Light Decomposition](https://nyaannyaan.github.io/library/tree/heavy-light-decomposition.hpp)（CC0 1.0）を参考にしています。
