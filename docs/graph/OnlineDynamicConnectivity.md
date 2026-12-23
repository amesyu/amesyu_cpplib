---
title: "OnlineDynamicConnectivity"
documentation_of: //src/graph/OnlineDynamicConnectivity.hpp
---

無向グラフの辺を追加・削除しながら、連結判定と連結成分ごとの頂点和の計算を行います。

頂点数を $N$、同時に存在する異なる辺の本数の最大値を $M$ とします。空間は $O(N\log N+M)$ です。

## コンストラクタ

```cpp
OnlineDynamicConnectivity g(int N)
OnlineDynamicConnectivity g(const std::vector<long long>& a)
```

頂点数 $N$、辺数 $0$ の無向グラフを作ります。各頂点の値を第 $1$ 形式では $0$ で、第 $2$ 形式では長さ $N$ の配列 `a` で初期化します。

**制約**

- $0 \le N \le 5\times 10^6$
- $0 \le M \le 10^8$
- 頂点の値と計算途中の和が `long long` に収まる

**計算量**

- 時間・空間ともに $\Theta(N)$

## link(u, v), cut(u, v)

```cpp
bool g.link(int u, int v)
bool g.cut(int u, int v)
```

`link(u, v)` は辺 $(u,v)$ を $1$ 本追加します。異なる連結成分を併合した場合に限り `true` を返します。

`cut(u, v)` は辺 $(u,v)$ を $1$ 本削除します。連結成分が $2$ つに分かれた場合に限り `true` を返します。

自己ループの追加と存在しない辺の削除は何もせず `false` を返します。

**制約**

- $0 \le u,v < N$
- 多重辺を許す
- 辺の多重度、半辺の番号、Euler Tour Tree の節点番号が `int` に収まる

**計算量**

- amortized expected $O(\log^2 N)$ 時間

## same(u, v), size(v), components()

```cpp
bool g.same(int u, int v)
int g.size(int v)
int g.components() const
```

`same(u, v)` は $u,v$ が同じ連結成分に属するか、`size(v)` は $v$ の属する連結成分の頂点数、`components()` は連結成分の個数を返します。

**制約**

- $0 \le u,v < N$

**計算量**

- `same(u, v)` と `size(v)` は amortized $O(\log N)$ 時間
- `components()` は $\Theta(1)$ 時間

## add(v, delta), component_sum(v)

```cpp
void g.add(int v, long long delta)
long long g.component_sum(int v)
```

`add(v, delta)` は頂点 $v$ の値に $\mathrm{delta}$ を加えます。`component_sum(v)` は $v$ の属する連結成分の頂点和を返します。

**制約**

- $0 \le v < N$

**計算量**

- amortized $O(\log N)$ 時間

## 使用例

```cpp
#include "src/graph/OnlineDynamicConnectivity.hpp"

int main() {
    OnlineDynamicConnectivity g({1, 2, 4});
    g.link(0, 1);
    g.link(1, 2);
    assert(g.same(0, 2));
    g.add(1, 10);
    g.cut(1, 2);
    assert(!g.same(0, 2));
    assert(g.component_sum(0) == 13);
}
```

## 参考

- [Holm, de Lichtenberg, Thorup, Poly-logarithmic Deterministic Fully-dynamic Algorithms for Connectivity, Minimum Spanning Forest, 2-edge, and Biconnectivity](https://www.cs.princeton.edu/courses/archive/fall03/cs528/handouts/Poly%20logarithmic.pdf)
