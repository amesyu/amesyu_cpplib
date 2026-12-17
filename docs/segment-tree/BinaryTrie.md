---
title: "Binary Trie (多重集合, 一括 XOR, 順位, XOR 最小値・最大値)"
documentation_of: //src/segment-tree/BinaryTrie.hpp
---

`BinaryTrie<T, Bits>` は 0 以上 2^Bits 未満の整数の多重集合です。`insert(x, n)` と `erase(x, n)` は n 個ずつ操作します。既定値は 1 です。削除時は `count(x) >= n` が必要です。

`xor_all(x)` は全要素を O(1) で更新します。`kth_smallest(k, bias)` と `kth_largest(k, bias)` は各要素と bias の XOR を、昇順または降順で 0 始まりの k 番目まで数えた値です。`lower_bound(x, bias)` と `upper_bound(x, bias)` は XOR 後の値が x 未満、x 以下の個数を返します。これらの操作は O(Bits) です。

## 使用例

```cpp
#include "src/segment-tree/BinaryTrie.hpp"

int main() {
    BinaryTrie<unsigned, 30> trie;
    trie.insert(5, 2);
    trie.insert(2);
    assert(trie.min_xor(4) == 1);
    trie.xor_all(4);
    assert(trie.count(1) == 2 && trie.kth_largest(0) == 6);
    trie.erase(1, 2);
}
```
