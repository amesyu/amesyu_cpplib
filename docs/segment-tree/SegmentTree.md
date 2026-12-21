---
title: "SegmentTree"
documentation_of: //src/segment-tree/SegmentTree.hpp
---

`segtree<M>` に値の型 `M::S`、結合的な演算 `M::op(a, b)`、単位元を返す `M::e()` を持つ型を渡します。積は `[l, r)` の左から右に取ります。

区間和なら [monoid::Sum](../monoid/Sum.hpp.html) を使えます。下の例は同じ演算を自分で定義する場合です。

以下では、モノイド演算 1 回の時間の上限を $C$ とし、値のコピーは定数時間とします。

## コンストラクタ

```cpp
segtree<M> seg(int N)
segtree<M> seg(const std::vector<S>& a)
```

長さ $N$ の列を作ります。長さ指定なら全要素を `M::e()` とし、配列指定なら `a` の各要素を初期値とします。

**制約**

- $0 \le N \le 10^8$
- `op` は結合則を満たす
- `e()` はその単位元

**計算量**

- 長さ指定は $O(N+C)$、配列指定は $O(CN)$ 時間
- 演算が定数時間の場合はどちらも $\Theta(N)$ 時間、$\Theta(N)$ 空間

## set, get

```cpp
void seg.set(int p, S x)
S seg.get(int p)
```

`set` は $a_p$ に $x$ を代入し、`get` は $a_p$ を返します。

**制約**

- $0 \le p < N$

**計算量**

- `set` は $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `get` は $\Theta(1)$ 時間

## prod, all_prod

```cpp
S seg.prod(int l, int r)
S seg.all_prod()
```

`prod` は $[l,r)$ の積を左から右の順に、`all_prod` は列全体の積を返します。空区間の積は `M::e()` です。

**制約**

- `prod` では $0 \le l \le r \le N$

**計算量**

- `prod` は $O(C\log N)$ 時間。演算が定数時間の場合は $\Theta(\log N)$ 時間
- `all_prod` と空でない全区間の `prod(0, N)` は $\Theta(1)$ 時間

## max_right, min_left

```cpp
int seg.max_right(int l, G g)
int seg.min_left(int r, G g)
```

`max_right` は `g(seg.prod(l, r)) = true` となる最大の $r$ を、`min_left` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right` では $0 \le l \le N$
- `min_left` では $0 \le r \le N$
- `g` は同じ引数に対して同じ値を返す
- `g(M::e()) = true`
- `g(seg.prod(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- `g` 1 回の時間の上限を $G$ とすると $O((C+G)\log N)$ 時間
- 演算と判定が定数時間の場合は $\Theta(\log N)$ 時間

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
