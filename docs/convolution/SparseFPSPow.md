---
title: "疎な形式的冪級数の非負整数乗 (非零項数 k, O(nk))"
documentation_of: //src/convolution/SparseFPSPow.hpp
---

`sparse_fps_pow(f, k, n)` は f の非負整数 k 乗を n 項まで求めます。定数項から順に係数を並べて渡します。法は n 以上の素数が必要です。非零項数 s が少ないときに有効で、係数の計算は O(n(s + 1)) です。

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
