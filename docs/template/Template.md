---
title: "Template"
documentation_of: //src/template/Template.hpp
---

競技プログラミングでよく使う型の別名、ループ用の `rep(i, n)`、入出力や最小値・最大値の更新に使う関数をまとめています。

## 使用例

```cpp
#include "src/template/Template.hpp"

int main() {
    vector<i64> a{3, 1, 4};
    i64 best = LINF;
    rep(i, a.size()) chmin(best, a[i]);
    out(best);
}
```

配列の最小値を出力します。

**出力例**

```text
1
```
