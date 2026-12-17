---
title: "Run Length Encoding"
documentation_of: //src/string/RunLengthEncoding.hpp
---

同じ文字が連続する区間を左から順に `{文字, 連続回数}` の組に変換します。空文字列なら空列を返します。計算量は O(n) です。

## 使用例

```cpp
#include "src/string/RunLengthEncoding.hpp"

int main() {
    auto runs = RunLengthEncoding("aaabbc");
    assert(runs.size() == 3 && runs[0].first == 'a' && runs[0].second == 3);
}
```
