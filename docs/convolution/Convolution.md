---
title: "Convolution"
documentation_of: //src/convolution/Convolution.hpp
---

## convolution

```cpp
std::vector<Mint> convolution(std::vector<Mint> a, std::vector<Mint> b)
```

長さ $N,M$ の列 `a`, `b` の畳み込みを固定した法 $P$ で計算します。どちらかが空の場合は空列を返します。

両方とも空でない場合は、長さ $L=N+M-1$ の列 $c$ を返します。各項は $c_k=\left(\sum_{i+j=k} a_i b_j\right) \bmod P$ です。

法が $998244353$ の場合は [Convolution998244353](Convolution998244353.hpp.html) も使えます。

**制約**

- $0 \le N,M \le 2^{31}-1$
- $N+M-1 \le 2^{31}-1$（両方とも空でない場合）
- `Mint` は法 $P$ の剰余型
- $1 \le P \le 2^{31}-1$
- $P$ は素数（$33 \le \min(N,M)$ の場合）
- $2^s \mid (P-1)$ かつ $N+M-1 \le 2^s$ を満たす非負整数 $s$ が存在する（$33 \le \min(N,M)$ の場合）

**計算量**

- $1 \le \min(N,M) \le 32$ の場合は $\Theta(NM)$ 時間
- $33 \le \min(N,M)$ の場合は $\Theta(L\log L)$ 時間
- 両方とも空でない場合は出力を含めて $\Theta(L)$ 空間

## 使用例

```cpp
#include "src/convolution/Convolution.hpp"

using mint = ModInt<998244353>;

int main() {
    std::vector<mint> a{1, 2}, b{3, 4};
    auto c = convolution(a, b);
    assert((c == std::vector<mint>{3, 10, 8}));
}
```
