---
title: "尺取り法 (各 l で条件を満たす最長の [l,r) の右端)"
documentation_of: //src/technique/TwoPointers.hpp
---

各左端 l に対して、条件を満たす最長区間 `[l, r)` の r を返します。区間を縮めても条件が成立することが必要です。`can_add(i)` は要素 i を追加できるかを状態を変えずに判定します。追加・削除の合計回数は O(n) です。

## 使用例

```cpp
#include "src/technique/TwoPointers.hpp"

int main() {
    std::vector<int> a{1, 2, 3};
    int sum = 0;
    auto r = two_pointers(3, [&](int i) { sum += a[i]; },
                         [&](int i) { sum -= a[i]; },
                         [&](int i) { return sum + a[i] <= 3; });
    assert((r == std::vector<int>{2, 2, 3}));
}
```
