---
title: "SlidingWindow"
documentation_of: //src/technique/SlidingWindow.hpp
---

## sliding_window(a, K, better)

```cpp
std::vector<T> sliding_window(const std::vector<T>& a, int K, Compare better = {})
```

長さ $K$ の各連続部分列の最小値を左から順に返します。`std::greater<>` で最大値を求めます。$K$ が配列長を超える場合は空列を返します。

**制約**

- 列の長さは $0 \le N \le 10^8$
- 窓幅は $1 \le K$
- `better(x, y)` は狭義弱順序を定める

**計算量**

- `better(x, y)` $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較が定数時間の場合は $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/technique/SlidingWindow.hpp"

int main() {
    auto v = sliding_window(std::vector<int>{3, 1, 4, 2}, 2);
    assert((v == std::vector<int>{1, 1, 2}));
}
```
