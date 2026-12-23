---
title: "Binom"
documentation_of: //src/math/Binom.hpp
---

組合せと順列の個数を素数 $P$ で割った余りを求めます。合成数を法とする場合や $n \ge P$ の場合は [BinomArbitraryMod](BinomArbitraryMod.hpp.html)、二項係数の累積和をオンラインで求める場合は [BinomPrefixSum](BinomPrefixSum.hpp.html) を使えます。

## コンストラクタ

```cpp
Binom b(int N = 2000000, long long P = 998244353)
```

$N$ までの階乗と逆階乗を前計算します。

**制約**

- $P$ は素数
- $0 \le N \le 10^8$
- $N < P \le 2^{31}-1$

**計算量**

- $\Theta(N+\log P)$ 時間、$\Theta(N)$ 空間

## factorial(i), inv_factorial(i)

```cpp
long long b.factorial(int i)
long long b.inv_factorial(int i)
```

$i!$ とその乗法逆元をそれぞれ返します。$i < 0$ の場合はどちらも $0$ を返します。

**制約**

- $i \le N$

**計算量**

- $\Theta(1)$ 時間

## get(i, k), perm(i, k)

```cpp
long long b.get(int i, int k)
long long b.perm(int i, int k)
```

`get(i, k)` は組合せの個数 $\binom{i}{k}$、`perm(i, k)` は順列の個数 $i!/(i-k)!$ を返します。$i < 0$、$k < 0$、$i < k$ のいずれかを満たす場合はどちらも $0$ を返します。

**制約**

- $i \le N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/math/Binom.hpp"

int main() {
    Binom b(10, 998244353);
    assert(b.get(5, 2) == 10);
    assert(b.perm(5, 2) == 20);
}
```
