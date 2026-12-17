---
title: "Suffix Array (SA-IS) / LCP Array"
documentation_of: //src/string/SuffixArray.hpp
---

`suffix_array(s)` は空でない接尾辞を辞書順に並べた開始位置の列です。`lcp_array(s, sa)` は隣接する接尾辞の最長共通接頭辞長を返します。文字列では O(n)、値域 `[0, upper]` の整数列は `suffix_array(a, upper)` で O(n + upper) です。

## 使用例

```cpp
#include "src/string/SuffixArray.hpp"

int main() {
    std::string s = "aba";
    auto sa = suffix_array(s);
    assert((sa == std::vector<int>{2, 0, 1}));
    assert((lcp_array(s, sa) == std::vector<int>{1, 0}));
}
```
