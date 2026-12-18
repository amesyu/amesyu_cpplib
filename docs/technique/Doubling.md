---
title: "ダブリング (k 回の遷移先と遷移に付随するモノイド積)"
documentation_of: //src/technique/Doubling.hpp
---

モノイドはセグメント木と同じく `S`, `op`, `e` を持つ型 `M` で渡します (`monoid::Monoid`)。`next[v]` と遷移の重み `value[v]`、最大遷移回数 K を渡します。`jump(v, k)` は k 回後の頂点と通過した重みの積、`prod(v, k)` は積のみを返します。前計算 O(n log(K + 1))、取得 O(log(k + 1)) です。K 回分の積が型に収まるようにしてください。

## 使用例

```cpp
#include "src/technique/Doubling.hpp"
#include "src/monoid/Sum.hpp"

int main() {
    Doubling<monoid::Sum<long long>> d({1, 2, 0}, {1, 2, 3}, 100);
    auto [v, sum] = d.jump(0, 4);
    assert(v == 1 && sum == 7);
}
```
