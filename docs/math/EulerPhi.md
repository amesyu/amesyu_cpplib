---
title: "EulerPhi"
documentation_of: //src/math/EulerPhi.hpp
---

オイラーの $\varphi$ 関数を計算します。

## euler_phi(N)

```cpp
long long euler_phi(long long N)
```

$1$ 以上 $N$ 以下で $N$ と互いに素な整数の個数を返します。

**制約**

- $1 \le N$

**計算量**

- $\Theta(\sqrt N)$ 時間、$\Theta(1)$ 追加空間

## euler_phi_table(N)

```cpp
std::vector<int> euler_phi_table(int N)
```

$N$ までの $\varphi$ 関数の値を一括で返します。

**制約**

- $0 \le N \le 10^8$

**計算量**

- $\Theta(N\log\log N)$ 時間、$\Theta(N)$ 空間

## 使用例

```cpp
#include "src/math/EulerPhi.hpp"

int main() {
    assert(euler_phi(12) == 4);
    auto phi = euler_phi_table(20);
    assert(phi[1] == 1 && phi[7] == 6);
}
```
