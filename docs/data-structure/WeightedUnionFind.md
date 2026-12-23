---
title: "WeightedUnionFind"
documentation_of: //src/data-structure/WeightedUnionFind.hpp
---

群の要素を重みとする素集合データ構造です。既定では整数の加法を使います。

`WeightedUnionFind<T, op, e, inv>` には、群の積 `op(a, b)`、単位元を返す `e()`、逆元を返す `inv(x)` を関数として渡します。これらの演算と等値判定は定数時間と仮定します。各演算に $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。$\alpha$ は逆アッカーマン関数です。

## コンストラクタ

```cpp
WeightedUnionFind<T, op, e, inv> uf(int N = 0)
```

各頂点が単独の集合に属する状態から始めます。

**制約**

- $0 \le N \le 10^8$
- `op(a, b)` は群の積
- `e()` は単位元
- `inv(x)` は $x$ の逆元

**計算量**

- $O(N)$ 時間、$\Theta(N)$ 空間

## merge(x, y, w), unite(x, y, w)

```cpp
int uf.merge(int x, int y, T w)
bool uf.unite(int x, int y, T w)
```

`merge(x, y, w)` は `diff(x, y) == w` という条件を課し、成功時に代表元、矛盾時に $-1$ を返します。`unite(x, y, w)` は新しく連結した場合に限り `true` を返します。

**制約**

- $0 \le x,y < N$

**計算量**

- amortized $O(\alpha(N))$ 時間

## leader(v), find(v), same(x, y), size(v)

```cpp
int uf.leader(int v)
int uf.find(int v)
bool uf.same(int x, int y)
int uf.size(int v)
```

`find(v)` は代表元、`same(x, y)` は $2$ 頂点が同じ集合に属するか、`size(v)` は所属する集合の要素数を返します。`leader(v)` は `find(v)` と同じです。

**制約**

- $0 \le v,x,y < N$

**計算量**

- amortized $O(\alpha(N))$ 時間

## weight(v), diff(x, y)

```cpp
T uf.weight(int v)
T uf.diff(int x, int y)
```

`weight(v)` は代表元を基準とした重みを、`diff(x, y)` は `op(inv(weight(x)), weight(y))` を返します。

**制約**

- $0 \le v,x,y < N$
- `diff(x, y)` では `same(x, y) = true`

**計算量**

- amortized $O(\alpha(N))$ 時間

## groups()

```cpp
std::vector<std::vector<int>> uf.groups()
```

各集合に属する頂点を列挙します。

**計算量**

- $O(N)$ 時間

## 使用例

```cpp
#include "src/data-structure/WeightedUnionFind.hpp"

int main() {
    WeightedUnionFind<> uf(3);
    uf.merge(0, 1, 5);
    uf.merge(1, 2, -2);
    assert(uf.diff(0, 2) == 3);
    assert(uf.merge(0, 2, 4) == -1);
}
```
