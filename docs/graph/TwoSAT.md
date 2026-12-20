---
title: "TwoSAT"
documentation_of: //src/graph/TwoSAT.hpp
---

`add_clause(i, f, j, g)` で `x[i] == f` または `x[j] == g` という条件を追加します。`satisfiable()` が真のとき `answer()` で解を 1 つ取得できます。判定時間は変数と節の個数の和に比例します。

## 使用例

```cpp
#include "src/graph/TwoSAT.hpp"

int main() {
    TwoSAT ts(2);
    ts.add_clause(0, true, 0, true);
    ts.add_clause(0, false, 1, true);
    assert(ts.satisfiable());
    assert(ts.answer()[0] && ts.answer()[1]);
}
```
