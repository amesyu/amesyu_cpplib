---
title: "Eratosthenes"
documentation_of: //src/math/Eratosthenes.hpp
---

エラトステネスの篩で素数を列挙します。

## コンストラクタ

```cpp
Eratosthenes sieve(int N)
```

$N$ 以下の最小素因数を前計算します。

**制約**

- $0 \le N \le 2^{31}-2$

**計算量**

- $\Theta(N\log\log N)$ 時間、$\Theta(N)$ 空間

## isPrime, min_factor, primes

```cpp
bool sieve.isPrime(int x)
int sieve.min_factor(int x)
const std::vector<int>& sieve.primes()
```

`isPrime` は $x$ が素数かを、`min_factor` は $x$ の最小素因数を返します。`primes` は $N$ 以下の素数の昇順列を参照で返します。

**制約**

- `isPrime` では $0 \le x \le N$
- `min_factor` では $2 \le x \le N$

**計算量**

- $\Theta(1)$ 時間

## get

```cpp
std::vector<int> sieve.get(int x)
```

$x$ の素因数を重複を含めて昇順で返します。

**制約**

- $1 \le x \le N$

**計算量**

- $\Theta(\log x)$ 時間

## 使用例

```cpp
#include "src/math/Eratosthenes.hpp"

int main() {
    Eratosthenes sieve(100);
    assert(sieve.isPrime(97));
    assert((sieve.get(12) == std::vector<int>{2, 2, 3}));
}
```
