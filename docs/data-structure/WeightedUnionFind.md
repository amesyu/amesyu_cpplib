---
title: "WeightedUnionFind"
documentation_of: //src/data-structure/WeightedUnionFind.hpp
---

群の要素を重みとする素集合データ構造です。既定では整数の加法を使います。群演算・等値判定の時間の上限を $C$ とします。$\alpha$ は逆アッカーマン関数です。

## コンストラクタ

```cpp
WeightedUnionFind<T, op, e, inv> uf(int N = 0)
```

各頂点が単独の集合に属する状態から始めます。

**制約**

- $0 \le N \le 10^8$
- `op` は群の積
- `e()` は単位元
- `inv(x)` は $x$ の逆元

**計算量**

- $O(N+C)$ 時間、$\Theta(N)$ 空間

## merge, unite

```cpp
int uf.merge(int x, int y, T w)
bool uf.unite(int x, int y, T w)
```

`merge(x, y, w)` は `diff(x, y) == w` という条件を課し、成功時に代表元、矛盾時に `-1` を返します。`unite` は新しく連結した場合に限り `true` を返します。

**制約**

- $0 \le x,y < N$

**計算量**

- amortized $O(C\alpha(N))$ 時間

## leader, find, same, size

```cpp
int uf.leader(int v)
int uf.find(int v)
bool uf.same(int x, int y)
int uf.size(int v)
```

`find` は代表元、`same` は 2 頂点が同じ集合に属するか、`size` は所属する集合の要素数を返します。`leader` は `find` と同じです。

**制約**

- $0 \le v,x,y < N$

**計算量**

- amortized $O(C\alpha(N))$ 時間

## weight, diff

```cpp
T uf.weight(int v)
T uf.diff(int x, int y)
```

`weight` は代表元を基準とした重みを、`diff` は `op(inv(weight(x)), weight(y))` を返します。

**制約**

- $0 \le v,x,y < N$
- `diff(x, y)` では `same(x, y) = true`

**計算量**

- amortized $O(C\alpha(N))$ 時間

## groups

```cpp
std::vector<std::vector<int>> uf.groups()
```

各集合に属する頂点を列挙します。

**計算量**

- $O(CN)$ 時間。演算が定数時間の場合は $\Theta(N)$ 時間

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
