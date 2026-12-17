---
title: "形式的冪級数 (NTT 対応の奇素数 mod, 精度 n < mod)"
documentation_of: //src/convolution/FormalPowerSeries.hpp
---

`FormalPowerSeries<>` は既定で法 998244353 を使います。定数項から順に係数を並べ、`pre(n)` で先頭 n 項を取り出します。不足分は 0 埋めです。

`inv(n)` は定数項が非零、`log(n)` は 1、`exp(n)` は 0 のときに使います。`pow(k, n)` は非負整数乗です。`sqrt(n)` は平方根がなければ空列を返します。精度 n を省略すると入力と同じ項数になります。法は NTT 対応の奇素数、精度は法未満とします。

## 使用例

```cpp
#include "src/convolution/FormalPowerSeries.hpp"

int main() {
    using FPS = FormalPowerSeries<>;
    FPS f{1, 1};
    auto g = f.pow(3, 4);
    assert((g == FPS{1, 3, 3, 1}));
    assert((f * f.inv(4)).pre(4) == FPS{1}.pre(4));
}
```
