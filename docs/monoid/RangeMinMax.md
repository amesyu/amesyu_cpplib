---
title: "区間 chmin・chmax・加算・代入と区間最小値・最大値"
documentation_of: //src/monoid/RangeMinMax.hpp
---

`lazy_segtree<M>` と `persistent_lazy_segtree<M>` の両方で使えます。名前空間は `monoid` で、`T` の既定値は `long long` です。

| 型 | `apply(l, r, f)` による各要素 x の更新 |
| --- | --- |
| `RangeChmin<T>` | `x = min(x, f)` |
| `RangeChmax<T>` | `x = max(x, f)` |
| `RangeClamp<T>` | `f = {lo, hi}` として `x = clamp(x, lo, hi)`。lo ≤ hi が必要 |
| `RangeAddMinMax<T>` | `x += f`。加算後の値と加算量の累積が型に収まること |
| `RangeSetMinMax<T>` | `x = f`。恒等作用は `std::nullopt` |

上限と下限を同じ木で更新するときは `M = monoid::RangeClamp<T>` を選び、`M::chmin(x)`、`M::chmax(x)`、`M::set(x)` を使います。

共通の `RangeMinMax<T>::S` は `{min, max}` を保持します。`{x}` で最小値と最大値がともに x の葉になります。`prod(l, r)` の結果は `.min`、`.max` で読み出します。空区間では `.empty()` が真になります。ゼロ列を作るには `std::vector<M::S>(n, M::S{0})` を渡します。長さだけを渡すと各葉は空になります。

chmin・chmax 後の区間和には、最大値の個数など追加の情報を使う Segment Tree Beats が必要になる場合があります。このヘッダーで取得できるのは最小値と最大値です。

## 使用例

```cpp
#include "src/monoid/RangeMinMax.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

int main() {
    using M = monoid::RangeClamp<>;
    std::vector<M::S> a{ {8}, {1}, {6}, {-2}};
    lazy_segtree<M> seg(a);
    seg.apply(0, 3, M::chmin(5));  // 5, 1, 5, -2
    seg.apply(1, 4, M::chmax(3));  // 5, 3, 5, 3
    auto x = seg.prod(0, 4);
    assert(x.min == 3 && x.max == 5);
    seg.apply(0, 4, {0, 2});
    assert(seg.all_prod().min == 2 && seg.all_prod().max == 2);
}
```
