---
title: "NTT 畳み込み (mod は素数, 変換長が mod-1 を割り切ること)"
documentation_of: //src/convolution/Convolution.hpp
---

次数の低い順に係数を渡し、積の係数列を取得します。片方が空なら空列です。NTT を使う場合は法 p を素数とし、出力長以上の最小の 2 冪が p − 1 を割り切る必要があります。出力長 n に対して O(n log n) です。

法が 998244353 の場合は [専用の高速版](convolution998244353.hpp.html) も使えます。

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
