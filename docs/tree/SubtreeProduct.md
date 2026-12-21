---
title: "SubtreeProduct"
documentation_of: //src/tree/SubtreeProduct.hpp
---

頂点数を $N$、モノイド演算 1 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
SubtreeProduct<M> t(const G& g, const std::vector<S>& a, int root = 0)
```

DFS の訪問順で各頂点の値を並べます。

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
S t.prod(int v)
```

頂点 $v$ 自身を含む部分木の積を DFS の訪問順で返します。

**制約**

- $0 \le v < N$

**計算量**

- $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間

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
