---
title: "Eratosthenes"
documentation_of: //src/math/Eratosthenes.hpp
---

エラトステネスの篩で素数を列挙します。最小素因数も必要なら `Eratosthenes`、素数列だけなら `enumerate_primes(N)`、大きな整数の近くの狭い区間だけを調べるなら [SegmentedSieve](SegmentedSieve.hpp.html) を使えます。

## enumerate_primes(N)

```cpp
std::vector<int> enumerate_primes(int N)
```

$N$ 以下の素数を昇順に返します。$N < 2$ なら空列です。奇数が合成数かどうかだけをビット列で管理し、最小素因数の表は作りません。

**制約**

- $0 \le N \le 10^8$

**計算量**

- $O(N\log\log N)$ 時間、出力を除き $O(N)$ ビット

## コンストラクタ

```cpp
Eratosthenes sieve(int N)
```

$N$ 以下の最小素因数を前計算します。

**制約**

- $0 \le N \le 10^8$

**計算量**

- $\Theta(N\log\log N)$ 時間、$\Theta(N)$ 空間

## isPrime(x), min_factor(x), primes()

```cpp
bool sieve.isPrime(int x)
int sieve.min_factor(int x)
const std::vector<int>& sieve.primes()
```

`isPrime(x)` は $x$ が素数かを、`min_factor(x)` は $x$ の最小素因数を返します。`primes()` は $N$ 以下の素数の昇順列を参照で返します。

**制約**

- `isPrime(x)` では $0 \le x \le N$
- `min_factor(x)` では $2 \le x \le N$

**計算量**

- $\Theta(1)$ 時間

## get(x)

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
    assert(enumerate_primes(100) == sieve.primes());
}
```
