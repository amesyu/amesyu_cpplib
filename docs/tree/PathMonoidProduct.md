---
title: "PathMonoidProduct"
documentation_of: //src/tree/PathMonoidProduct.hpp
---

木の各頂点の値を更新しながら、指定した経路上の積を始点から終点の順に求めます。

頂点数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

文字列の連結を使う場合は、連結やコピーに文字列の長さに応じた時間がかかります。

## コンストラクタ

```cpp
PathMonoidProduct<M, G> t(G& g, const std::vector<S>& a, int root = 0)
```

各頂点の値を `a` で初期化します。隣接リストの順序が変わります。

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

## prod(u, v, vertex)

```cpp
S t.prod(int u, int v, bool vertex = true)
```

`prod(u, v)` は $u$ から $v$ に進む順で両端を含めて積を計算します。非可換な演算も使えます。`prod(u, v, false)` は最小共通祖先を除くので、辺の値を子側に置いた場合に使えます。

**制約**

- $0 \le u,v < N$

**計算量**

- $O(\log^2 N)$ 時間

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

経路上の文字列を始点から終点の順に連結します。
