---
title: "UnionFind"
documentation_of: //src/data-structure/UnionFind.hpp
---

素集合の併合と連結判定を行います。$\alpha$ は逆アッカーマン関数です。

## コンストラクタ

```cpp
UnionFind uf(int N)
```

各頂点が単独の集合に属する状態から始めます。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## unite(x, y), unite(x, y, f)

```cpp
bool uf.unite(int x, int y)
bool uf.unite(int x, int y, const F& f)
```

集合を併合します。新しく連結した場合に限り `true` を返します。第 $3$ 引数があれば、併合に成功したときに `f(残る代表元, 吸収される代表元)` を呼びます。

**制約**

- $0 \le x,y < N$

**計算量**

- amortized $O(\alpha(N))$ 時間。併合に成功した場合は `f(残る代表元, 吸収される代表元)` $1$ 回の実行時間が加わる

## find(v), same(x, y), size(v)

```cpp
int uf.find(int v)
bool uf.same(int x, int y)
int uf.size(int v)
```

`find(v)` は代表元、`same(x, y)` は $2$ 頂点が同じ集合に属するか、`size(v)` は所属する集合の要素数を返します。

**制約**

- $0 \le v,x,y < N$

**計算量**

- amortized $O(\alpha(N))$ 時間

## 使用例

```cpp
#include "src/data-structure/UnionFind.hpp"

int main() {
    UnionFind uf(4);
    uf.unite(0, 2);
    assert(uf.same(2, 0) && uf.size(2) == 2);
}
```
