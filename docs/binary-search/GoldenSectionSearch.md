---
title: "GoldenSectionSearch"
documentation_of: //src/binary-search/GoldenSectionSearch.hpp
---

## golden_section_search(l, r, f, better, iterations)

```cpp
T golden_section_search(T l, T r, F f, Compare better = {}, int iterations = 100)
```

黄金分割で閉区間 $[l,r]$ における `f(x)` の最小点を近似します。`std::greater<>` を渡すと最大点を探します。

**制約**

- `T` は浮動小数点型
- $l \le r$
- $0 \le \mathrm{iterations} \le 10^8$
- 最小化では最小区間の左側で狭義単調減少かつ右側で狭義単調増加
- 最大化では最大区間の左側で狭義単調増加かつ右側で狭義単調減少

**計算量**

- $K$ 回の反復で `f(x)` を $K+2$ 回、`better(a, b)` を $K$ 回呼ぶ
- 評価と比較の時間の上限をそれぞれ $F,C$ とすると $O(K(F+C))$ 時間
- 評価と比較が定数時間の場合は $\Theta(K)$ 時間

## 使用例

```cpp
#include "src/binary-search/GoldenSectionSearch.hpp"

int main() {
    auto x = golden_section_search(-5.0, 5.0, [](double t) { return t * t; });
    assert(std::abs(x) < 1e-8);
}
```
