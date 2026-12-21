---
title: "MonotoneMinima"
documentation_of: //src/data-structure/MonotoneMinima.hpp
---

## monotone_minima

```cpp
std::vector<int> monotone_minima(int H, int W, Better better)
```

行列 $A$（$H$ 行 $W$ 列）について、各行で最小値を取る最も左の列番号を返します。$H=0$ では `better` を呼ばずに空列を返します。

**制約**

- $0 \le H \le 10^8$
- $1 \le W \le 2^{31}-1$（$1 \le H$）
- 各行の最小値を取る最も左の列番号は行番号に対して広義単調増加
- `better(i, j, k) = true` と $A_{i,j} < A_{i,k}$ が同値（$0 \le i < H$ かつ $0 \le j,k < W$）

**計算量**

- `better` 1 回の時間の上限を $C$ とすると、$2 \le H$ の場合は $O(H+CW\log H)$ 時間。比較が定数時間の場合は $\Theta(H+W\log H)$ 時間
- $H=1$ の場合は比較が $W-1$ 回
- $H=0$ の場合は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/MonotoneMinima.hpp"

int main() {
    auto col = monotone_minima(3, 4, [](int i, int j, int k) {
        return std::abs(i - j) < std::abs(i - k);
    });
    assert(col[2] == 2);
}
```
