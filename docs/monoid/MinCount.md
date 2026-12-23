---
title: "MinCount"
documentation_of: //src/monoid/MinCount.hpp
---

`monoid::MinCount<T, Count>` は区間加算に対応し、区間の最小値とその出現回数を求めるモノイドです。`T` と `Count` の既定値はどちらも `int` です。

`M = monoid::MinCount<T, Count>` とします。`M::S` は最小値とその値を取る要素の重みの総和を持ちます。`{値}` と書くと重みは $1$ です。`{値, 長さ}` とすると、最小値を取る区間の長さを合算できます。

`M::op(a, b)` は最小値が小さい側を採用し、同値なら重みを足します。`M::e()` は重み $0$ の単位元を返します。`M::mapping(f, x)` は最小値にだけ加算し、単位元は変えません。`M::composition(f, g)` は加算量の和を、`M::id()` は $0$ を返します。

`M` は [`monoid::LazyMonoid`](Monoid.hpp.html) を満たすため、通常版と永続版のどちらの遅延セグメント木にも渡せます。従来の名前 `MinCount<T, Count>` でも使えます。

**計算量**

- `T` と `Count` の演算とコピーが定数時間なら、各オラクルは $O(1)$ 時間

**制約**

- 各要素の重みは正
- 重みの合計が `Count` に収まる

## 使用例

```cpp
#include "src/monoid/MinCount.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

using M = monoid::MinCount<long long>;

int main() {
    std::vector<M::S> a{ {3}, {1}, {2}};
    lazy_segtree<M> seg(a);
    seg.apply(2, 3, -1);
    auto [mn, count] = seg.all_prod();
    assert(mn == 1 && count == 2);
}
```
