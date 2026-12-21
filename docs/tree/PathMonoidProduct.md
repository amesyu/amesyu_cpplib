---
title: "PathMonoidProduct"
documentation_of: //src/tree/PathMonoidProduct.hpp
---

頂点数を $N$、モノイド演算 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
PathMonoidProduct<M, G> t(G& g, const std::vector<S>& a, int root = 0)
```

各頂点の値を `a` で初期化します。隣接リストの順序が変わります。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が $0$ から $N-1$ までの木
- 初期値 `a` は頂点番号順で長さ $N$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- $O(CN)$ 時間。演算が定数時間の場合は $\Theta(N)$ 時間

## set, get

```cpp
void t.set(int v, S x)
S t.get(int v)
```

`set` は頂点 $v$ に $x$ を代入し、`get` は現在の値を返します。

**制約**

- $0 \le v < N$

**計算量**

- `set` は $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `get` は $\Theta(1)$ 時間

## prod

```cpp
S t.prod(int u, int v, bool vertex = true)
```

`prod(u, v)` は $u$ から $v$ に進む順で両端を含めて積を計算します。非可換な演算も使えます。`prod(u, v, false)` は最小共通祖先を除くので、辺の値を子側に置いた場合に使えます。

**制約**

- $0 \le u,v < N$

**計算量**

- $O(C\log^2 N)$ 時間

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
