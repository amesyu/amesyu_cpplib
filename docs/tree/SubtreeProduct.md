---
title: "SubtreeProduct"
documentation_of: //src/tree/SubtreeProduct.hpp
---

木の各頂点の値を更新しながら、指定した部分木の積を DFS の訪問順に求めます。

頂点数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## コンストラクタ

```cpp
SubtreeProduct<M> t(const G& g, const std::vector<S>& a, int root = 0)
```

DFS の訪問順で各頂点の値を並べます。

**制約**

- $1 \le N \le 10^8$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が 0-indexed の木
- 初期値 `a` は頂点番号順で長さ $N$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- $O(N)$ 時間

## set(v, x), get(v)

```cpp
void t.set(int v, S x)
S t.get(int v)
```

`set(v, x)` は頂点 $v$ に $x$ を代入し、`get(v)` は現在の値を返します。

**制約**

- $0 \le v < N$

**計算量**

- `set(v, x)` は $O(\log N)$ 時間
- `get(v)` は $O(1)$ 時間

## prod(v)

```cpp
S t.prod(int v)
```

頂点 $v$ 自身を含む部分木の積を DFS の訪問順で返します。

**制約**

- $0 \le v < N$

**計算量**

- $O(\log N)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/tree/SubtreeProduct.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    SubtreeProduct<monoid::Sum<>> sub(g, {1, 2, 3, 4});
    sub.set(3, 8);
    assert(sub.prod(1) == 13);
}
```
