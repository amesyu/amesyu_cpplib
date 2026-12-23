---
title: "SegmentedSieve"
documentation_of: //src/math/SegmentedSieve.hpp
---

区間篩で半開区間 $[L,R)$ に含まれる素数を列挙します。

## コンストラクタ

```cpp
SegmentedSieve sieve(long long L, long long R)
```

[エラトステネスの篩](Eratosthenes.hpp.html) で $\sqrt{R-1}$ 以下の素数を列挙し、各素数 $p$ について $\max(p^2,\lceil L/p\rceil p)$ から順に $p$ の倍数を除きます。$0$ と $1$ は素数に含めません。$L=R$ なら空列を作ります。

**制約**

- $0 \le L \le R \le 10^{16}$
- $R-L \le 10^8$

**計算量**

区間幅を $W=R-L$ とします。区間が狭くても、$R$ が大きいと $\sqrt{R-1}$ 以下の素数の列挙に時間とメモリが必要です。

- $O((\sqrt R+W)\log\log R)$ 時間
- $O(\sqrt R+W)$ 空間

## isPrime(x), primes()

```cpp
bool sieve.isPrime(long long x) const
const std::vector<long long>& sieve.primes() const
```

`isPrime(x)` は整数 $x$ が素数かどうかを返します。`primes()` は区間内の素数を昇順に並べた列を const 参照で返します。

**制約**

- `isPrime(x)` では $L \le x < R$

**計算量**

- どちらも $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/math/SegmentedSieve.hpp"

int main() {
    SegmentedSieve sieve(10, 19);
    assert(sieve.isPrime(17) && !sieve.isPrime(15));
    assert((sieve.primes() == std::vector<long long>{11, 13, 17}));
}
```
