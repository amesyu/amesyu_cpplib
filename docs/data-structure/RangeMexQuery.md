---
title: "Range Mex Query (オフライン, O((n+q) log n))"
documentation_of: //src/data-structure/RangeMexQuery.hpp
---

`add(l, r)` で区間 `[l, r)` を登録します。`run()` は各区間に現れない最小の非負整数を登録順に返します。長さ n、クエリ数 q で全体 O((n + q) log n) です。

## 使用例

```cpp
#include "src/data-structure/RangeMexQuery.hpp"

int main() {
    RangeMexQuery mex({0, 2, 1, 0});
    mex.add(0, 2);
    mex.add(0, 3);
    assert((mex.run() == std::vector<int>{1, 3}));
}
```
