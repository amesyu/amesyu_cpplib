---
title: "ワイルドカード付き文字列照合 (両側の ? に対応, O(n log n))"
documentation_of: //src/string/WildcardPatternMatching.hpp
---

`wildcard_pattern_matching(text, pattern)` は各開始位置で一致するかを真偽値の列で返します。両方の文字列で `?` が任意の 1 文字に一致します。第 3 引数で記号を変更できます。パターンが長すぎれば空列です。畳み込みで O((n + m) log(n + m)) で照合します。

## 使用例

```cpp
#include "src/string/WildcardPatternMatching.hpp"

int main() {
    auto ok = wildcard_pattern_matching("abac", "a?");
    assert(ok.size() == 3 && ok[0] && !ok[1] && ok[2]);
}
```
