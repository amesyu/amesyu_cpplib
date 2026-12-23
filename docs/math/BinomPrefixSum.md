---
title: "BinomPrefixSum"
documentation_of: //src/math/BinomPrefixSum.hpp
---

二項係数の累積和 $S(n,k)=\left(\sum_{i=0}^{k}\binom{n}{i}\right)\bmod M$ をオンラインで求めます。$n$ の上限 $N$ を決めておけば、前の答えに応じて次の $n,k$ を選べます。法 $M$ は合成数でも構いません。

## コンストラクタ

```cpp
BinomPrefixSum prefix(int N, int M = 998244353, int B = 0)
```

ブロック幅を $B$ として累積和の一部を前計算します。$B=0$ を指定すると $\max(1,\lfloor\sqrt{N}\rfloor)$ を使います。計算量では、実際に使うブロック幅を $B$ とします。
ブロック幅を小さくすると、前計算の時間とメモリは増えますが、クエリごとの計算量は小さくなります。

**制約**

- $0 \le N \le 10^8$
- $1 \le M \le 2^{31}-1$
- $0 \le B \le 2^{31}-1$
- ブロック幅を指定する場合（$B>0$）は $N/B \le 10^4$

**計算量**

[BinomArbitraryMod](BinomArbitraryMod.hpp.html) の `get(n, k)` $1$ 回の時間の上限を $C$ とします。

- `BinomArbitraryMod` の構築に加えて $O(N+CN^2/B)$ 時間、$O(N+(N/B)^2)$ 空間
- $M$ が素数で $M > N$ かつ既定のブロック幅の場合、法の素因数分解を除いて $O(N\sqrt N)$ 時間、$O(N)$ 空間

## sum(n, k)

```cpp
long long prefix.sum(int n, int k) const
```

右端 $k$ を含む累積和 $S(n,k)$ を返します。$k < 0$ なら $0$、$k \ge n$ なら $2^n \bmod M$ を返します。

**制約**

- $0 \le n \le N$

**計算量**

- $O(BC)$ 時間、$\Theta(1)$ 追加空間
- $M$ が素数で $M > N$ かつ既定のブロック幅の場合は $O(\sqrt N)$ 時間

## 仕組み

$n$ と $k$ がともに $B$ の倍数となる点の累積和を保存します。二項係数の対称性から $S(n,k) \equiv 2^n-S(n,n-k-1) \pmod M$ が成り立つため、各行の中央付近までの値だけを保持します。

クエリでは $n$ を直前の $B$ の倍数に切り下げ、$k$ を最も近い $B$ の倍数に丸めます。その点の累積和から、次の関係を使って目的の値を求めます。

- $S(n+1,k) \equiv 2S(n,k)-\binom{n}{k} \pmod M$
- $S(n,k)-S(n,k-1) \equiv \binom{n}{k} \pmod M$

この計算には $2$ の逆元が不要なので、$M$ が偶数でも使えます。

## 使用例

```cpp
#include "src/math/BinomPrefixSum.hpp"

int main() {
    BinomPrefixSum prefix(1000);
    assert(prefix.sum(5, 2) == 16);
    assert(prefix.sum(5, -1) == 0);
    assert(prefix.sum(5, 5) == 32);
    BinomPrefixSum composite(100, 12);
    assert(composite.sum(5, 2) == 4);
}
```

## 参考

- [二項係数の prefix sum（オンライン）](https://miscalculation53.github.io/library/math/modint/binomial_prefix_sum.hpp)
