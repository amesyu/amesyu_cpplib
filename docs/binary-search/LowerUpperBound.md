---
title: "ソート済み列に対する lower_bound / upper_bound の添字"
documentation_of: //src/binary-search/LowerUpperBound.hpp
---

昇順にソートした列で、`lower_bound_index` は x 以上、`upper_bound_index` は x より大きい最初の要素の添字を返します。見つからなければ列の長さです。比較関数はソート時と揃えてください。

## 使用例

```cpp
#include "src/binary-search/LowerUpperBound.hpp"

int main() {
    std::vector<int> a{1, 2, 2, 5};
    assert(lower_bound_index(a, 2) == 1);
    assert(upper_bound_index(a, 2) == 3);
}
```
