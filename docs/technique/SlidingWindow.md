---
title: "スライド最小値 (比較関数を指定可, O(n))"
documentation_of: //src/technique/SlidingWindow.hpp
---

各長さ k の連続部分列について、既定では最小値を左から順に返します。`std::greater<>` を渡すと最大値になります。k は正とし、配列長を超えると空列を返します。全体 O(n) です。

## 使用例

```cpp
#include "src/technique/SlidingWindow.hpp"

int main() {
    auto v = sliding_window(std::vector<int>{3, 1, 4, 2}, 2);
    assert((v == std::vector<int>{1, 1, 2}));
}
```
