---
title: "RangeSum"
documentation_of: //src/monoid/RangeSum.hpp
---

区間更新と区間の和の取得に使うモノイドです。下表の型を `M` として、`lazy_segtree<M>` と `persistent_lazy_segtree<M>` の両方で使えます。名前空間は `monoid` で、`T` の既定値は `long long` です。`ModInt` も使えます。

| 型 | `apply(l, r, f)` の作用 | `f` の指定例 |
| --- | --- | --- |
| `RangeAddSum<T>` | 各要素に加算 | `3` |
| `RangeSetSum<T>` | 各要素に代入 | `0` |
| `RangeAffineSum<T>` | 各要素 $x$ を $ax + b$ に更新 | `{2, 3}` |

加算、乗算、代入を混ぜる場合は `M = monoid::RangeAffineSum<T>` を選び、`M::add(x)`、`M::mul(x)`、`M::set(x)` を渡します。代入専用の `RangeSetSum` は `std::nullopt` を恒等作用に使うため、$0$ も代入できます。

## 初期化と取得

共通の `RangeSum<T>::S` は `{sum, len}` を保持します。`{x}` は長さ $1$ の要素で、`prod(l, r).sum` が半開区間の和です。空区間は `{0, 0}` です。

長さ $N$ のゼロ列には `std::vector<M::S>(N, M::S{0})` を渡します。`lazy_segtree<M>(N)` は各葉を長さ $0$ の単位元で初期化するため、区間加算や代入で和が変わりません。

**計算量**

- `T` の演算とコピーが定数時間なら、[`monoid::LazyMonoid`](Monoid.hpp.html) の各オラクルは $O(1)$ 時間

**制約**

- 各区間の和と合成後の係数が `T` に収まる
- 長さ $1$ の葉には `M::S{x}` を使う

## 使用例

```cpp
#include "src/monoid/RangeSum.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

int main() {
    using M = monoid::RangeAffineSum<>;
    std::vector<M::S> a{ {1}, {2}, {3}};
    lazy_segtree<M> seg(a);
    seg.apply(0, 2, M::add(4));  // 5, 6, 3
    seg.apply(1, 3, M::mul(2));  // 5, 12, 6
    seg.apply(0, 1, M::set(0));  // 0, 12, 6
    assert(seg.all_prod().sum == 18);
    seg.apply(0, 3, {2, 1});    // 1, 25, 13
    assert(seg.prod(1, 3).sum == 38);
}
```
