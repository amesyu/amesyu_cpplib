---
title: "InclusionExclusion"
documentation_of: //src/technique/InclusionExclusion.hpp
---

## inclusion_exclusion(N, f)

```cpp
auto inclusion_exclusion(int N, F f)
```

包除原理で $N$ 個の集合の和集合の大きさを求めます。空でない部分集合ごとに `f(mask)` を呼びます。

**制約**

- $0 \le N < 64$
- `f(mask)` はビットが立っている集合すべての共通部分の大きさを返す
- 途中の加減算が `f(mask)` の戻り値の型に収まる

**計算量**

- `f(mask)` $1$ 回の時間の上限を $F$ として $O(F\cdot 2^N)$ 時間
- `f(mask)` が定数時間の場合は $\Theta(2^N)$ 時間

## 使用例

```cpp
#include "src/technique/InclusionExclusion.hpp"

int main() {
    // 2 集合の大きさがそれぞれ 5、共通部分の大きさが 2
    int n = inclusion_exclusion(2, [](auto mask) { return mask == 3 ? 2 : 5; });
    assert(n == 8);
}
```
