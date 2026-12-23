---
title: "MonotonicStack"
documentation_of: //src/data-structure/MonotonicStack.hpp
---

## monotonic_stack(a, comp)

```cpp
std::vector<std::pair<int, int>> monotonic_stack(const std::vector<T>& a, Compare comp = {})
```

各位置について、値が自分より小さい最寄りの要素の添字を左右 $1$ 組で返します。なければ左は $-1$、右は $N$ を返します。`std::greater<>` を渡すと大小が反転します。

**制約**

- 入力長は $0 \le N \le 10^8$
- `comp(x, y)` は狭義弱順序を定める

**計算量**

- `comp(x, y)` $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較が定数時間の場合は $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/data-structure/MonotonicStack.hpp"

int main() {
    auto lr = monotonic_stack(std::vector<int>{2, 4, 4, 1});
    assert(lr[1].first == 0 && lr[1].second == 3);
}
```
