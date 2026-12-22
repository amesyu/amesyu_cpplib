---
title: "BinomArbitraryMod"
documentation_of: //src/math/BinomArbitraryMod.hpp
---

任意の正整数 $M$ を法として、二項係数 $\binom{n}{k} \bmod M$ を求めます。$M$ が合成数の場合や $n \ge M$ の場合にも使えます。$M$ が素数で $n < M$ のときは、階乗や順列も扱える [Binom](Binom.hpp.html) が使えます。

## コンストラクタ

```cpp
BinomArbitraryMod binom(int M)
BinomArbitraryMod binom(long long N, int M)
```

第 1 形式では $n$ の上限を $N=2^{63}-1$ とします。第 2 形式では上限 $N$ を指定し、前計算する表を小さくできます。例えば $M=10^9+7$ の場合、上限を省略すると階乗と逆階乗の表だけで約 8 GB 必要です。

$M$ を素因数分解し、各素数冪 $q=p^e$ について、$p$ の倍数を除いた階乗とその逆元を前計算します。

**制約**

- $1 \le M \le 2^{31}-1$
- $0 \le N \le 2^{63}-1$

**計算量**

$M$ の素因数分解を $M=\prod_i p_i^{e_i}$ とし、$D=\sum_i\min(N+1,p_i^{e_i})$ とします。

- $O(\sqrt M+D)$ 時間、$O(D+\log M+1)$ 空間

## get

```cpp
long long binom.get(long long n, long long k) const
```

二項係数 $\binom{n}{k}$ を $M$ で割った余りを返します。$k < 0$、$k > n$、$M=1$ のいずれかを満たす場合は 0 を返します。

**制約**

- $n \le N$

**計算量**

- $O(1+\sum_i (1+\log_{p_i}(n+1)))$ 時間、$O(1)$ 追加空間
- $M$ が素数かつ $0 \le n < M$ の場合は $\Theta(1)$ 時間

## 仕組み

各素数冪 $q=p^e$ について、$n,k,n-k$ をそれぞれ $p$ で繰り返し割り、$\binom{n}{k}$ に含まれる $p$ の指数を求めます。指数が $e$ 以上なら、$q$ で割った余りは 0 です。

$p$ の倍数を除いた積は、連続する $q$ 個の整数を 1 ブロックとして計算します。1 ブロックの積は、法 $q$ のもとで $p=2$ かつ $e \ge 3$ なら $1$、それ以外なら $-1$ と合同です。最後に中国剰余定理で各剰余を合成します。

## 使用例

```cpp
#include "src/math/BinomArbitraryMod.hpp"

int main() {
    BinomArbitraryMod small(12);
    assert(small.get(10, 4) == 6);
    assert(small.get(1000000000000000000LL, 1) == 4);

    BinomArbitraryMod bounded(200000, 1000000000);
    assert(bounded.get(20, 10) == 184756);
}
```
