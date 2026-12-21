---
title: "SparseFPSPow"
documentation_of: //src/convolution/SparseFPSPow.hpp
---

## sparse_fps_pow

```cpp
std::vector<Mint> sparse_fps_pow(const std::vector<Mint>& f, long long k, int N)
```

定数項から順に並べた係数列 `f` の $k$ 乗を先頭 $N$ 項まで求めます。非零項が少ない場合に有効です。

**制約**

- 入力長 $M$ は $0 \le M \le 10^8$
- 出力長 $N$ は $0 \le N \le \min(P,10^8)$
- 指数 $k$ は $0 \le k \le 2^{63}-1$
- 法 $P$ は素数

**計算量**

- 法 $P$ を固定し、非零項の数を $S$ とすると、$1 \le k$ で $O(M+N+NS+\log k)$ 時間
- $k=0$ の場合は $\Theta(N)$ 時間
- 出力を含めて $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/convolution/SparseFPSPow.hpp"
#include "src/math/ModInt.hpp"

using mint = ModInt<998244353>;

int main() {
    std::vector<mint> f{1, 0, 1};
    auto g = sparse_fps_pow(f, 2, 5);
    assert((g == std::vector<mint>{1, 0, 2, 0, 1}));
}
```
