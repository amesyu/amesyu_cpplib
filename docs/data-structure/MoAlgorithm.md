---
title: "Mo's Algorithm (オフライン区間クエリ)"
documentation_of: //src/data-structure/MoAlgorithm.hpp
---

`add(l, r)` で半開区間を登録し、`run(add, del, answer)` で一括処理します。空区間から始め、追加・削除には要素の添字、回答には登録順の番号が渡ります。左右で処理が異なるときは `run(add_left, add_right, del_left, del_right, answer)` を使います。

## 使用例

```cpp
#include "src/data-structure/MoAlgorithm.hpp"

int main() {
    std::vector<int> a{3, 1, 4};
    MoAlgorithm mo(3);
    mo.add(1, 3);
    int sum = 0;
    mo.run([&](int i) { sum += a[i]; },
           [&](int i) { sum -= a[i]; },
           [&](int id) { assert(id == 0 && sum == 5); });
}
```
