---
title: "Rolling Hash (2 基数)"
documentation_of: //src/string/RollingHash.hpp
---

文字列を O(n) で前計算し、`get(l, r)` で `[l, r)` の 2 基数のハッシュをまとめて O(1) で取得します。等長部分文字列の比較に使えます。異なる部分文字列でも衝突する可能性があります。

## 使用例

```cpp
#include "src/string/RollingHash.hpp"

int main() {
    RollingHash h("abcabc");
    assert(h.get(0, 3) == h.get(3, 6));
}
```
