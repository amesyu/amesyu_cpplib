---
title: "TernarySearch"
documentation_of: //src/binary-search/TernarySearch.hpp
---

## ternary_search(l, r, f, better, iterations)

```cpp
T ternary_search(T l, T r, F f, Compare better = {}, int iterations = 100)
```

閉区間 $[l,r]$ で `f(x)` を最小にする点を返します。実数では近似値を返します。`std::greater<>` を渡すと最大点を探します。

**制約**

- $l \le r$
- 最小化では最小区間の左側で狭義単調減少かつ右側で狭義単調増加
- 最大化では最大区間の左側で狭義単調増加かつ右側で狭義単調減少
- 実数の場合は $0 \le \mathrm{iterations} \le 10^8$

**計算量**

- `f(x)` と `better(a, b)` $1$ 回の時間の上限をそれぞれ $F,C$ とする
- 整数では $N=r-l+1$ として $O((F+C)\log N)$ 時間。評価と比較が定数時間の場合は $\Theta(\log N)$ 時間
- 実数では $K=\mathrm{iterations}$ として $O((F+C)K)$ 時間。評価と比較が定数時間の場合は $\Theta(K)$ 時間
- $1$ 反復あたり評価 $2$ 回、比較 $1$ 回

## 使用例

```cpp
#include "src/binary-search/TernarySearch.hpp"

int main() {
    int x = ternary_search(-10, 10, [](int t) { return (t - 3) * (t - 3); });
    assert(x == 3);
}
```
