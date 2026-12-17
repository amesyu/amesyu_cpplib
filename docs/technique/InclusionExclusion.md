---
title: "包除原理 (f(mask) は選んだ集合の共通部分の大きさ)"
documentation_of: //src/technique/InclusionExclusion.hpp
---

`f(mask)` に選んだ集合すべての共通部分の大きさを返す関数を指定します。空でない部分集合を列挙して和集合の大きさを返します。集合数は 64 未満で、関数を 2^n − 1 回評価します。

## 使用例

```cpp
#include "src/technique/InclusionExclusion.hpp"

int main() {
    // 2 集合の大きさがそれぞれ 5、共通部分の大きさが 2
    int n = inclusion_exclusion(2, [](auto mask) { return mask == 3 ? 2 : 5; });
    assert(n == 8);
}
```
