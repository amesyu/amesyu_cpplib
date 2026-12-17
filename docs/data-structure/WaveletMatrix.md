---
title: "Wavelet Matrix (座標圧縮付き, クエリ O(log σ))"
documentation_of: //src/data-structure/WaveletMatrix.hpp
---

静的配列の `[l, r)` で、`kth_smallest(l, r, k)` は小さい方から 0 始まりで k 番目の値を返します。`range_freq(l, r, a, b)` は値が `[a, b)` に入る要素数です。異なる値の数を σ として各クエリは O(log(σ + 1)) です。

## 使用例

```cpp
#include "src/data-structure/WaveletMatrix.hpp"

int main() {
    WaveletMatrix<int> wm({5, -1, 2, 2});
    assert(wm.kth_smallest(0, 4, 1) == 2);
    assert(wm.range_freq(0, 4, 2, 5) == 2);
}
```
