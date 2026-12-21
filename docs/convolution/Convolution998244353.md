---
title: "Convolution998244353"
documentation_of: //src/convolution/Convolution998244353.hpp
---

## convolution998244353

```cpp
std::vector<T> convolution998244353(const std::vector<T>& a, const std::vector<T>& b)
```

長さ $N,M$ の列 `a`, `b` の畳み込みを法 $998244353$ で計算します。どちらかが空の場合は空列を返します。

両方とも空でない場合は、長さ $L=N+M-1$ の列 $c$ を返します。各項は $c_k=\left(\sum_{i+j=k} a_i b_j\right) \bmod 998244353$ です。

整数型の入力には負の値や $998244353$ 以上の値も使えます。戻り値の各要素は $0 \le c_k < 998244353$ を満たします。

他の法には [Convolution](Convolution.hpp.html) を使えます。

**制約**

- $N+M-1 \le 2^{23} = 8\,388\,608$（両方とも空でない場合）
- `T` は `ModInt<998244353>` または `std::numeric_limits<T>::digits >= 30` を満たす整数型（`int`, `unsigned int`, `long long`, `unsigned long long` など）

**計算量**

- どちらかが空の場合は $\Theta(1)$ 時間・空間
- $1 \le \min(N,M) \le 32$ の場合は $\Theta(NM)$ 時間
- $33 \le \min(N,M)$ の場合は $\Theta(L\log L)$ 時間
- 両方とも空でない場合は出力を含めて $\Theta(L)$ 空間

## 使用例

```cpp
#include "src/convolution/Convolution998244353.hpp"

int main() {
    std::vector<int> a{1, -2}, b{3, 4};
    auto c = convolution998244353(a, b);
    assert((c == std::vector<int>{3, 998244351, 998244345}));

    using mint = ModInt<998244353>;
    std::vector<mint> f{1, 2, 3};
    auto square = convolution998244353(f, f);
    assert((square == std::vector<mint>{1, 4, 10, 12, 9}));
}
```
