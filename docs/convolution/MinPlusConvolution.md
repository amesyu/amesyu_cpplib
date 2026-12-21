---
title: "MinPlusConvolution"
documentation_of: //src/convolution/MinPlusConvolution.hpp
---

$c_k = \min_{i+j=k}(a_i+b_j)$ を返します。どちらかが空なら空列を返します。`a` と `b` の長さをそれぞれ $N,M$ とします。

## min_plus_convolution

```cpp
std::vector<T> min_plus_convolution(const std::vector<T>& a, const std::vector<T>& b)
```

第 2 引数が凸である場合に使います。

**制約**

- $0 \le N,M \le 2^{31}-1$
- 両方とも空でないとき $N+M-1 \le 2^{31}-1$
- `min_plus_convolution` では $b$ の隣接差が広義単調増加
- 各和 $a_i+b_j$ が `T` に収まる

**計算量**

- 両方とも空でないとき $O((N+M)\log(N+M))$ 時間、出力を含めて $\Theta(N+M)$ 空間

## min_plus_convolution_concave

```cpp
std::vector<T> min_plus_convolution_concave(const std::vector<T>& a, const std::vector<T>& b)
```

両方の列が凹である場合に使います。

**制約**

- $0 \le N,M \le 10^8$
- `min_plus_convolution_concave` では $a,b$ の隣接差がともに広義単調減少
- 各和 $a_i+b_j$ が `T` に収まる

**計算量**

- 両方とも空でないとき、時間・空間ともに $\Theta(N+M)$

## 使用例

```cpp
#include "src/convolution/MinPlusConvolution.hpp"

int main() {
    std::vector<int> a{3, 1}, b{0, 1, 4};
    auto c = min_plus_convolution(a, b);
    assert((c == std::vector<int>{3, 1, 2, 5}));
}
```
