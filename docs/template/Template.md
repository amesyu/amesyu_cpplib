---
title: "Contest Template"
documentation_of: //src/template/Template.hpp
---

競技用の型別名、入出力、更新関数をまとめています。`rep(i, n)` は `[0, n)`、`rep(i, l, r)` は `[l, r)` のループです。`rep(i, l, r, d)` は d ずつ進み、d > 0 なら `i < r` の間、d < 0 なら `i > r` の間続けます (d = 0 は assert で弾きます)。例えば `rep(i, n - 1, -1, -1)` は n − 1 から 0 まで降順に回ります。端点と d は最初に 1 回だけ評価します。`all(a)` はイテレータ対です。`chmin` と `chmax` は更新時に真を返します。GCC の AVX2 指定を含むため、実行環境の対応を確認してください。

## 使用例

```cpp
#include "src/template/Template.hpp"

int main() {
    vector<i64> a{4, 2, 7};
    i64 best = LINF;
    rep(i, std::ssize(a)) chmin(best, a[i]);
    assert(best == 2);
    i64 s = 0;
    rep(i, 2, -1, -1) s = s * 10 + a[i];  // 7, 2, 4 の順
    assert(s == 724);
}
```
