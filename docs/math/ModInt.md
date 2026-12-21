---
title: "ModInt"
documentation_of: //src/math/ModInt.hpp
---

法 $M$ をコンパイル時に指定する剰余型です。

## コンストラクタ

```cpp
ModInt<M> a
ModInt<M> a(long long x)
```

引数を省略した場合は 0 です。`a.x` に $[0,M)$ の代表元を保持します。

**制約**

- $1 \le M \le 2^{31}-1$

## pow

```cpp
ModInt<M> a.pow(long long k)
```

$a^k$ を返します。

**制約**

- $0 \le k$

**計算量**

- $\Theta(\log k)$ 時間。$k=0$ の場合は $\Theta(1)$ 時間

## inv, 除算

```cpp
ModInt<M> a.inv()
b / a
```

`inv` は $a$ の乗法逆元を返します。除算ではこの逆元を掛けます。

**制約**

- `a.inv()` と `b / a` では $\gcd(a.x,M)=1$

**計算量**

- $\Theta(\log M)$ 時間

## 使用例

```cpp
#include "src/math/ModInt.hpp"

int main() {
    using mint = ModInt<998244353>;
    mint x = -3;
    assert(x.pow(2).x == 9);
    assert(x * x.inv() == mint(1));
}
```
