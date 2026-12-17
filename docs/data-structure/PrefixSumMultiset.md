---
title: "Prefix Sum Multiset (Treap)"
documentation_of: //src/data-structure/PrefixSumMultiset.hpp
---

重複を許す Treap です。`get(k)` は 0 始まりの k 番目、`prefix_sum(k)` は先頭 k 個の和を返します。全要素が非負なら `lower_bound_prefix_sum(x)` で和が x 以上になる最小の個数を探せます。届かなければ `size() + 1` です。各操作は期待 O(log n) です。

## 使用例

```cpp
#include "src/data-structure/PrefixSumMultiset.hpp"

int main() {
    PrefixSumMultiset<long long> a;
    a.insert(5);
    a.insert(2);
    a.insert(2);
    assert(a.prefix_sum(2) == 4);
    assert(a.lower_bound_prefix_sum(6) == 3);
    a.erase(2);
}
```
