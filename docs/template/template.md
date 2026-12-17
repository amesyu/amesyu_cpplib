---
title: "Contest Template"
documentation_of: //src/template/template.hpp
---

競技用の型別名、入出力、更新関数をまとめています。`rep(i, n)` は 0 から n − 1 までのループ、`all(a)` はイテレータ対です。`chmin` と `chmax` は更新時に真を返します。GCC の AVX2 指定を含むため、実行環境の対応を確認してください。

## 使用例

```cpp
#include "src/template/template.hpp"

int main() {
    vector<i64> a{4, 2, 7};
    i64 best = LINF;
    rep(i, std::ssize(a)) chmin(best, a[i]);
    assert(best == 2);
}
```
