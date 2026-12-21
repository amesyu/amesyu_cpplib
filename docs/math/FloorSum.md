---
title: "FloorSum"
documentation_of: //src/math/FloorSum.hpp
---

## floor_sum

```cpp
T floor_sum(T N, T M, T a, T b)
```

$\displaystyle\sum_{i=0}^{N-1}\left\lfloor\frac{ai+b}{M}\right\rfloor$ を返します。

$\mathrm{max}(T)$ は `std::numeric_limits<T>::max()` を表します。

**制約**

- $0 \le N,a,b \le \mathrm{max}(T)$
- $1 \le M \le \mathrm{max}(T)$
- 途中の積や和と最終結果が `T` に収まる

**計算量**

- $2 \le M$ の場合は時間・追加空間ともに $\Theta(\log M)$
- $M=1$ の場合は時間・追加空間ともに $\Theta(1)$

## 使用例

```cpp
#include "src/math/FloorSum.hpp"

int main() {
    // 0 + 1 + 1 + 2
    assert(floor_sum<long long>(4, 3, 2, 1) == 4);
}
```
