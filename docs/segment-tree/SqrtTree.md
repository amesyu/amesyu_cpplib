---
title: "SqrtTree"
documentation_of: //src/segment-tree/SqrtTree.hpp
---

静的な配列の区間積を前計算し、半開区間 $[l,r)$ の積を左から右の順で求めます。

要素数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## コンストラクタ

```cpp
SqrtTree<M> t(const std::vector<S>& a)
```

配列 `a` の区間積を前計算します。

**制約**

- 配列の長さは $0 \le N \le 2\times 10^7$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- $O(N \log \log N)$ 時間
- $\Theta(N \log \log N)$ 空間

## get(p), prod(l, r)

```cpp
S t.get(int p)
S t.prod(int l, int r)
```

`get(p)` は $a_p$ を、`prod(l, r)` は $[l,r)$ の積を返します。空区間では `M::e()` を返します。

**制約**

- `get(p)` では $0 \le p < N$
- `prod(l, r)` では $0 \le l \le r \le N$

**計算量**

- どちらも $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/SqrtTree.hpp"

int main() {
    SqrtTree<monoid::Sum<>> t({2, 3, 4, 5});
    assert(t.prod(1, 4) == 12);
}
```
