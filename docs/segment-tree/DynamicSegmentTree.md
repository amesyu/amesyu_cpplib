---
title: "DynamicSegmentTree"
documentation_of: //src/segment-tree/DynamicSegmentTree.hpp
---

疎な配列の区間積を管理します。`Index` の既定値は `long long` です。モノイド演算 1 回の時間の上限を $C$ とします。以下では、保持する座標数を $K$ とします。使用する空間は $\Theta(K)$ です。

## コンストラクタ

```cpp
dynamic_segtree<M, Index> seg
dynamic_segtree<M, Index> seg(Index N)
dynamic_segtree<M, Index> seg(Index lo, Index hi)
dynamic_segtree<M, Index> seg(const std::vector<S>& a)
```

対象を $[0,N)$ または $[\mathrm{lo},\mathrm{hi})$ とし、初期値をすべて `M::e()` とします。引数を省略したときの範囲は $[0,\mathrm{max}(\mathrm{Index}))$ です。$\mathrm{max}(\mathrm{Index})$ は `std::numeric_limits<Index>::max()` を表します。配列を指定すると各添字の値を `a` で初期化します。

**制約**

- 長さ指定では $0 \le N \le \mathrm{max}(\mathrm{Index})$
- 範囲指定では $\mathrm{lo} \le \mathrm{hi}$
- 配列指定では $0 \le N \le \min(10^8,\mathrm{max}(\mathrm{Index}))$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- 座標範囲の指定のみの場合は $\Theta(1)$ 時間
- 長さ $N$ の配列指定では $O(CN)$ 時間。演算が定数時間の場合は $\Theta(N)$ 時間

## set, get

```cpp
void seg.set(Index p, S x)
S seg.get(Index p)
```

`set` は位置 $p$ に $x$ を代入し、`get` はその位置の値を返します。未設定の場合は `M::e()` を返します。

**制約**

- $\mathrm{lo} \le p < \mathrm{hi}$

**計算量**

- `set` は $O(C\log K)$ 時間。演算が定数時間の場合は $\Theta(\log K)$ 時間
- `get` は $O(\log K+C)$ 時間。演算が定数時間の場合は $\Theta(\log K)$ 時間

## prod, all_prod

```cpp
S seg.prod(Index l, Index r)
S seg.all_prod()
```

`prod` は $[l,r)$ の積を座標順に、`all_prod` は全体の積を返します。

**制約**

- `prod` では $\mathrm{lo} \le l \le r \le \mathrm{hi}$

**計算量**

- `prod` は $O(C\log K)$ 時間。演算が定数時間の場合は $\Theta(\log K)$ 時間
- `all_prod` は $O(C)$ 時間。演算が定数時間の場合は $\Theta(1)$ 時間

## max_right, min_left

```cpp
Index seg.max_right(Index l, G g)
Index seg.min_left(Index r, G g)
```

`max_right` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right` では $\mathrm{lo} \le l \le \mathrm{hi}$
- `min_left` では $\mathrm{lo} \le r \le \mathrm{hi}$
- `g` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- 判定 1 回の時間の上限を $G$ とすると $O((C+G)\log K)$ 時間。演算と判定が定数時間の場合は $\Theta(\log K)$ 時間

## node_count

```cpp
int seg.node_count()
```

保持している座標数を返します。値を `M::e()` に戻した座標も数えます。

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/DynamicSegmentTree.hpp"

int main() {
    dynamic_segtree<monoid::Sum<>> seg(1LL << 60);
    seg.set(3, 5);
    seg.set(1LL << 50, 8);
    assert(seg.prod(0, 1LL << 50) == 5);
    assert(seg.all_prod() == 13 && seg.node_count() == 2);
}
```
