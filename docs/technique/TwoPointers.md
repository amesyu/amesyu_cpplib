---
title: "TwoPointers"
documentation_of: //src/technique/TwoPointers.hpp
---

## two_pointers(N, add, remove, can_add)

```cpp
std::vector<int> two_pointers(int N, Add add, Remove remove, Check can_add)
```

各左端 $l$ に対し、条件を満たす最長の半開区間 $[l,r)$ の右端 $r$ を返します。

**制約**

- $0 \le N \le 10^8$
- 空区間は条件を満たす
- 条件を満たす区間を縮めても条件が成立する
- 初期状態は空区間
- 右端に要素 $i$ を追加しても条件を満たすときに限り `can_add(i) = true`
- `can_add(i)` は状態を変更しない
- `add(i)` は右端への追加を行う
- `remove(i)` は左端からの削除を行う

**計算量**

- `can_add(i)` は高々 $2N$ 回、`add(i)` と `remove(i)` はそれぞれ高々 $N$ 回
- 各呼び出しの時間の上限をそれぞれ $C,A,R$ として $O(N(C+A+R))$ 時間
- すべて定数時間の場合は $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/technique/TwoPointers.hpp"

int main() {
    std::vector<int> a{1, 2, 3};
    int sum = 0;
    auto r = two_pointers(3, [&](int i) { sum += a[i]; },
                         [&](int i) { sum -= a[i]; },
                         [&](int i) { return sum + a[i] <= 3; });
    assert((r == std::vector<int>{2, 2, 3}));
}
```
