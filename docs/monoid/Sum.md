---
title: "Sum (区間和)"
documentation_of: //src/monoid/Sum.hpp
---

`monoid::Sum<T>` は区間和を求めるモノイドです。型 `T` の既定値は `long long` です。値を加算し、空区間には 0 を返します。`long long` のほか `ModInt` など、加算と 0 の構築ができる型を指定できます。途中の和も型に収まるようにしてください。

## 使用例

```cpp
#include "src/monoid/Sum.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using M = monoid::Sum<>;
    segtree<M> seg(std::vector<long long>{2, 3, 5, 7});
    assert(seg.prod(1, 4) == 15);
    assert(seg.prod(0, 3) == 10);
    assert(seg.prod(2, 2) == M::e());
}
```
