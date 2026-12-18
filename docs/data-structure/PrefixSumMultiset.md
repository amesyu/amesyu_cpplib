---
title: "Prefix Sum Multiset (Treap)"
documentation_of: //src/data-structure/PrefixSumMultiset.hpp
---

重複を許す Treap です。`get(k)` は 0 始まりの k 番目、`prefix_sum(k)` は先頭 k 個の和を返します。全要素が非負なら `lower_bound_prefix_sum(x)` で和が x 以上になる最小の個数を探せます。届かなければ `size() + 1` です。挿入・削除と各クエリは期待 O(log n) です。

コピーすると各ノードを複製するため、片方への挿入・削除はもう片方に影響しません。コピー構築には O(n) の時間と追加空間が必要です。ムーブ後の元の木は空になります。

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
    auto b = a;
    b.erase(2);
    assert(a.size() == 3 && b.size() == 2);
}
```
