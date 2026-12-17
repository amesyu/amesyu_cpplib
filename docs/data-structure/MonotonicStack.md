---
title: "単調スタック (左右で最も近い, 自分より小さい要素の添字)"
documentation_of: //src/data-structure/MonotonicStack.hpp
---

各位置について、値が自分より小さい最寄りの要素の添字を左右 1 組で返します。なければ左は -1、右は n です。`std::greater<>` を渡すと大小が反転します。計算量は O(n) です。

## 使用例

```cpp
#include "src/data-structure/MonotonicStack.hpp"

int main() {
    auto lr = monotonic_stack(std::vector<int>{2, 4, 4, 1});
    assert(lr[1].first == 0 && lr[1].second == 3);
}
```
