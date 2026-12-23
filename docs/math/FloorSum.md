---
title: "FloorSum"
documentation_of: //src/math/FloorSum.hpp
---

## floor_sum(N, M, a, b)

```cpp
T floor_sum(T N, T M, T a, T b)
```

$\displaystyle\sum_{i=0}^{N-1}\left\lfloor\frac{ai+b}{M}\right\rfloor$ を返します。

$\mathrm{max}(T)$ は `std::numeric_limits<T>::max()` を表します。

**制約**

- $0 \le N,a,b \le \mathrm{max}(T)$
- $1 \le M \le \mathrm{max}(T)$
- `T` は `bool` 以外の整数型で、最終結果が `T` に収まる
- $64$ ビット以下の整数型では、途中の $aN+b$ を符号なし $128$ ビット整数で計算する。それより大きい型では、途中の積や和も `T` に収まること

**計算量**

- $O(\log M)$ 時間、$\Theta(1)$ 追加空間

## 使用例

```cpp
#include "src/math/FloorSum.hpp"

int main() {
    // 0 + 1 + 1 + 2
    assert(floor_sum<long long>(4, 3, 2, 1) == 4);
}
```
