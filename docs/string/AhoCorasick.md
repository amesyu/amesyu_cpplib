---
title: "Aho-Corasick (複数パターンの出現回数)"
documentation_of: //src/string/AhoCorasick.hpp
---

`add(s)` でパターンを登録し、すべて登録してから `build()` を呼びます。`count(text)` は登録順に、重なりを含む出現回数を返します。同じパターンを複数登録できます。空文字列はテキスト長 + 1 回と数えます。

## 使用例

```cpp
#include "src/string/AhoCorasick.hpp"

int main() {
    AhoCorasick ac;
    ac.add("a");
    ac.add("aa");
    ac.build();
    assert((ac.count("aaa") == std::vector<int>{3, 2}));
}
```
