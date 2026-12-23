---
title: "PersistentSegmentTree"
documentation_of: //src/segment-tree/PersistentSegmentTree.hpp
---

過去の版を残したまま、列の要素を $1$ つ更新した新しい版を作れます。どの版でも区間積を求められます。

要素数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

長さ $N$ の列を $Q$ 回更新し、すべての版を保持する場合は、更新に合計 $O(Q\log N)$ の追加空間を使います。

## コンストラクタ

```cpp
persistent_segtree<M> seg(int N = 0)
persistent_segtree<M> seg(const std::vector<S>& a)
```

全要素が `M::e()` の長さ $N$ の列、または配列 `a` で初期化した列を作ります。

**制約**

- 長さ指定では $0 \le N$
- 配列指定では $0 \le N \le 10^8$
- すべての版を保持する場合は $0 \le Q \le 4\times 10^6$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- 長さ指定では $O(1)$ 時間、$\Theta(1)$ 空間
- 配列指定では $O(N)$ 時間、$\Theta(N)$ 空間

## set(p, x), get(p)

```cpp
persistent_segtree<M> seg.set(int p, S x)
S seg.get(int p)
```

`set(p, x)` は $a_p$ を $x$ に変更した版を返します。`get(p)` はこの版の $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- $O(\log N)$ 時間
- `set(p, x)` の更新ごとの追加空間は $\Theta(\log N)$

## prod(l, r), all_prod()

```cpp
S seg.prod(int l, int r)
S seg.all_prod()
```

`prod(l, r)` は $[l,r)$ の積を左から右の順に、`all_prod()` は列全体の積を返します。空区間の積は `M::e()` です。

**制約**

- `prod(l, r)` では $0 \le l \le r \le N$

**計算量**

- `prod(l, r)` は $O(\log N)$ 時間
- `all_prod()` は $O(1)$ 時間

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/PersistentSegmentTree.hpp"

int main() {
    persistent_segtree<monoid::Sum<>> a(8);
    auto b = a.set(3, 7);
    auto c = b.set(1, 2);
    assert(b.all_prod() == 7 && c.prod(1, 4) == 9);
}
```
