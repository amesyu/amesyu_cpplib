---
title: "BinomArbitraryMod"
documentation_of: //src/math/BinomArbitraryMod.hpp
---

任意の正整数 $M$ を法として、二項係数 $\binom{n}{k} \bmod M$ を求めます。$M$ が合成数の場合や $n \ge M$ の場合にも使えます。$M$ が素数で $n < M$ のときは、階乗や順列も扱える [Binom](Binom.hpp.html) が使えます。

## コンストラクタ

```cpp
BinomArbitraryMod binom(long long N, int M)
```

`get(n, k)` に渡す $n$ の上限 $N$ と法 $M$ を指定します。$M$ を素因数分解し、各素数冪 $q=p^e$ について、$p$ の倍数を除いた階乗とその逆元を $\min(N,q-1)$ まで前計算します。

法に大きな素数冪が含まれると、$N$ によっては表が非常に大きくなります。例えば $M=10^9+7$ で `N = LLONG_MAX` とすると、`int` が 4 バイトの環境では 2 つの表だけで約 8 GB 必要です。$N=200\,000$ なら約 1.6 MB で済みます。

**制約**

- $1 \le M \le 2^{31}-1$
- $0 \le N \le 2^{63}-1$

**計算量**

$M$ の素因数分解を $M=\prod_i p_i^{e_i}$ とし、$D=\sum_i\min(N+1,p_i^{e_i})$ とします。

- $O(\sqrt M+D)$ 時間、$O(D+\log M)$ 空間

## get

```cpp
long long binom.get(long long n, long long k) const
```

二項係数 $\binom{n}{k}$ を $M$ で割った余りを返します。$k < 0$、$k > n$、$M=1$ のいずれかを満たす場合は 0 を返します。

**制約**

- $n \le N$

**計算量**

$M$ の異なる素因数の個数を $\omega(M)$ とします。

- $O(\omega(M)\log n)$ 時間、$O(1)$ 追加空間
- $M=1$ または $n \le 1$ の場合は $\Theta(1)$ 時間
- $M$ が素数かつ $0 \le n < M$ の場合は $\Theta(1)$ 時間

## 仕組み

各素数冪 $q=p^e$ について、$n,k,n-k$ をそれぞれ $p$ で繰り返し割り、$\binom{n}{k}$ に含まれる $p$ の指数を求めます。指数が $e$ 以上なら、$q$ で割った余りは 0 です。

$p$ の倍数を除いた積は、連続する $q$ 個の整数を 1 ブロックとして計算します。1 ブロックの積は、法 $q$ のもとで $p=2$ かつ $e \ge 3$ なら $1$、それ以外なら $-1$ と合同です。最後に中国剰余定理で各剰余を合成します。

## 使用例

```cpp
#include "src/math/BinomArbitraryMod.hpp"

int main() {
    BinomArbitraryMod small(LLONG_MAX, 12);
    assert(small.get(10, 4) == 6);
    assert(small.get(1000000000000000000LL, 1) == 4);

    BinomArbitraryMod bounded(200000, 1000000000);
    assert(bounded.get(20, 10) == 184756);
}
```
