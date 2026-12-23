---
title: "SegmentTree"
documentation_of: //src/segment-tree/SegmentTree.hpp
---

`segtree<M>` は、列の要素を $1$ つずつ更新しながら、半開区間 $[l,r)$ の積を求められます。積は左から右の順に計算します。

要素数を $N$ とします。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクル、探索の判定 `g(x)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

区間和なら [monoid::Sum](../monoid/Sum.hpp.html) を使えます。使用例では同じ演算を自分で定義しています。

## コンストラクタ

```cpp
segtree<M> seg(int N)
segtree<M> seg(const std::vector<S>& a)
```

長さ $N$ の列を作ります。長さ指定なら全要素を `M::e()` とし、配列指定なら `a` の各要素を初期値とします。

**制約**

- $0 \le N \le 10^8$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元

**計算量**

- どちらも $O(N)$ 時間、$\Theta(N)$ 空間

## set(p, x), get(p)

```cpp
void seg.set(int p, S x)
S seg.get(int p)
```

`set(p, x)` は $a_p$ に $x$ を代入し、`get(p)` は $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- `set(p, x)` は $O(\log N)$ 時間
- `get(p)` は $O(1)$ 時間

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

## max_right(l, g), min_left(r, g)

```cpp
int seg.max_right(int l, G g)
int seg.min_left(int r, G g)
```

`max_right(l, g)` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left(r, g)` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right(l, g)` では $0 \le l \le N$
- `min_left(r, g)` では $0 \le r \le N$
- `g(x)` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- どちらも $O(\log N)$ 時間

## 使用例

```cpp
#include "src/segment-tree/SegmentTree.hpp"

struct Sum {
    using S = long long;
    static S op(S a, S b) { return a + b; }
    static S e() { return 0; }
};

int main() {
    segtree<Sum> seg(std::vector<long long>{1, 2, 4});
    seg.set(1, 3);
    assert(seg.prod(1, 3) == 7);
    assert(seg.max_right(0, [](long long s) { return s <= 4; }) == 2);
}
```
