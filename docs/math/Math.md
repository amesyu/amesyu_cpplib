---
title: "Math"
documentation_of: //src/math/Math.hpp
---

剰余を求める `mod(a, M)`、累乗を求める `ipow(a, k)`、拡張ユークリッドの互除法を使う `extGcd(a, b, x, y)` をまとめています。

## mod(a, M)

```cpp
long long mod(long long a, long long M)
```

$a$ を $M$ で割った余りを $[0,M)$ の範囲で返します。

**制約**

- $1 \le M$

## ipow(a, k)

```cpp
T ipow(T a, long long k)
```

$a^k$ を返します。

**制約**

- $0 \le k$
- $1$ と途中の積が `T` に収まる

**計算量**

- 乗算回数は $\Theta(\log k)$ 回。乗算 $1$ 回の時間の上限を $C$ とすると $O(C\log k)$ 時間
- $k=0$ の場合は乗算を行わない

## extGcd(a, b, x, y)

```cpp
long long extGcd(long long a, long long b, long long& x, long long& y)
```

最大公約数 $d$ を返し、$ax+by=d$ を満たす整数を `x` と `y` に書き込みます。

**制約**

- $0 \le a,b$

**計算量**

- 入力の上限を $M$ とすると、時間と追加空間は $\Theta(\log M)$

## 使用例

```cpp
#include "src/math/Math.hpp"

int main() {
    assert(mod(-1, 5) == 4 && ipow(3LL, 4) == 81);
    long long x, y;
    auto g = extGcd(12, 18, x, y);
    assert(g == 6 && 12 * x + 18 * y == g);
}
```
