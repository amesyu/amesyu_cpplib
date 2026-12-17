---
title: "Eertree (回文木, 節点 0 と 1 は長さ -1 と 0 の根)"
documentation_of: //src/string/Eertree.hpp
---

`add(c)` は文字を末尾に加え、最長の回文接尾辞に対応する節点番号を返します。`size()` は異なる空でない回文の個数です。`counts()[v]` で節点 v の出現回数を参照できます。番号 0 と 1 は根です。

## 使用例

```cpp
#include "src/string/Eertree.hpp"

int main() {
    Eertree t("ab");
    int v = t.add('a');
    assert(t.size() == 3 && t[v].len == 3);
    assert(t.counts()[v] == 1);
}
```
