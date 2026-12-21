---
title: "PathSum"
documentation_of: //src/tree/PathSum.hpp
---

木のパス上の頂点和を求めます。

## コンストラクタ

```cpp
PathSum<T> ps(const Tree& g, const std::vector<T>& a, int root = 0)
```

各頂点の値を `a` で初期化します。

**制約**

- $1 \le N \le 2^{29}-1$
- $0 \le \mathrm{root} < N$
- 入力は頂点番号が $0$ から $N-1$ までの木
- 初期値 `a` は頂点番号順で長さ $N$
- 和と差が `T` に収まる

**計算量**

- 時間・空間ともに $\Theta(N\log N)$

## add, set, get

```cpp
void ps.add(int v, T x)
void ps.set(int v, T x)
T ps.get(int v)
```

`add` は頂点 $v$ に $x$ を加算し、`set` は $x$ を代入します。`get` は現在の値を返します。

**制約**

- $0 \le v < N$

**計算量**

- `add` と `set` は $\Theta(\log N)$ 時間
- `get` は $\Theta(1)$ 時間

## root_sum, sum

```cpp
T ps.root_sum(int v)
T ps.sum(int u, int v)
```

`root_sum` は根から $v$、`sum` は $u$ から $v$ までのパス上の頂点和を返します。両端を含みます。

**制約**

- $0 \le u,v < N$

**計算量**

- $\Theta(\log N)$ 時間

## 使用例

```cpp
#include "src/tree/PathSum.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    PathSum<long long> sum(g, {1, 2, 3, 4});
    sum.add(1, 10);
    assert(sum.sum(2, 3) == 19);
}
```
