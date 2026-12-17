---
title: "Z Algorithm (各接尾辞と全体の最長共通接頭辞長)"
documentation_of: //src/string/ZAlgorithm.hpp
---

`z_algorithm(s)` は各 i について、列全体と i から始まる接尾辞の最長共通接頭辞長を O(n) で求めます。空列なら空列、それ以外では `z[0]` が列の長さです。

## 使用例

```cpp
#include "src/string/ZAlgorithm.hpp"

int main() {
    auto z = z_algorithm("ababa");
    assert((z == std::vector<int>{5, 0, 3, 0, 1}));
}
```
