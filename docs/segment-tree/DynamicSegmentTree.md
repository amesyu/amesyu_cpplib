---
title: "DynamicSegmentTree"
documentation_of: //src/segment-tree/DynamicSegmentTree.hpp
---

疎な配列の区間積を管理します。保持する座標数を $K$ とすると、使用する空間は $\Theta(K)$ です。

整数キーの型 `Key` の既定値は `long long` です。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクル、探索の判定 `g(x)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## コンストラクタ

```cpp
dynamic_segtree<M, Key> seg
dynamic_segtree<M, Key> seg(Key N)
dynamic_segtree<M, Key> seg(Key lo, Key hi)
dynamic_segtree<M, Key> seg(const std::vector<S>& a)
```

対象を $[0,N)$ または $[\mathrm{lo},\mathrm{hi})$ とし、初期値をすべて `M::e()` とします。引数を省略したときの範囲は $[0,\mathrm{max}(\mathrm{Key}))$ です。$\mathrm{max}(\mathrm{Key})$ は `std::numeric_limits<Key>::max()` を表します。配列を指定すると各添字の値を `a` で初期化します。

**制約**

- 長さ指定では $0 \le N \le \mathrm{max}(\mathrm{Key})$
- 範囲指定では $\mathrm{lo} \le \mathrm{hi}$
- 配列指定では $0 \le N \le \min(10^8,\mathrm{max}(\mathrm{Key}))$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- 座標範囲の指定のみの場合は $O(1)$ 時間
- 長さ $N$ の配列指定では $O(N)$ 時間

## set(p, x), get(p)

```cpp
void seg.set(Key p, S x)
S seg.get(Key p)
```

`set(p, x)` は位置 $p$ に $x$ を代入し、`get(p)` はその位置の値を返します。未設定の場合は `M::e()` を返します。

**制約**

- $\mathrm{lo} \le p < \mathrm{hi}$
- 更新後に保持する座標数は $K \le 10^8$

**計算量**

- どちらも $O(\log K)$ 時間

## prod(l, r), all_prod()

```cpp
S seg.prod(Key l, Key r)
S seg.all_prod()
```

`prod(l, r)` は $[l,r)$ の積を座標順に、`all_prod()` は全体の積を返します。

**制約**

- `prod(l, r)` では $\mathrm{lo} \le l \le r \le \mathrm{hi}$

**計算量**

- `prod(l, r)` は $O(\log K)$ 時間
- `all_prod()` は $O(1)$ 時間

## max_right(l, g), min_left(r, g)

```cpp
Key seg.max_right(Key l, G g)
Key seg.min_left(Key r, G g)
```

`max_right(l, g)` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left(r, g)` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right(l, g)` では $\mathrm{lo} \le l \le \mathrm{hi}$
- `min_left(r, g)` では $\mathrm{lo} \le r \le \mathrm{hi}$
- `g(x)` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- どちらも $O(\log K)$ 時間

## node_count()

```cpp
int seg.node_count()
```

保持している座標数を返します。値を `M::e()` に戻した座標も数えます。

**計算量**

- $O(1)$ 時間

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
