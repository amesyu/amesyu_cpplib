---
title: "Manacher (中心 i/2 の最長回文の長さ, 2n-1 要素)"
documentation_of: //src/string/Manacher.hpp
---

各中心での最長回文の長さを O(n) で返します。`len[2*i]` は文字 i が中心、`len[2*i + 1]` は文字 i と i + 1 の間が中心です。空文字列の結果は空列です。

## 使用例

```cpp
#include "src/string/Manacher.hpp"

int main() {
    auto len = manacher("abba");
    assert(len[3] == 4 && len[2] == 1);
}
```
