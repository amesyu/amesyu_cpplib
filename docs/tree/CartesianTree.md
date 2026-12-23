---
title: "CartesianTree"
documentation_of: //src/tree/CartesianTree.hpp
---

## コンストラクタ

```cpp
CartesianTree<T> t(const std::vector<T>& v)
```

空でない配列から最小値を根とする二分木を作ります。通りがけ順の走査が元の配列順に一致します。`par`、`left`、`right` は親、左の子、右の子の添字で、存在しないときは $-1$ です。

**制約**

- 入力長は $1 \le N \le 10^8$
- 要素型は `>` で比較できる

**計算量**

- 比較 $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較が定数時間の場合は $\Theta(N)$ 時間
- $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/tree/CartesianTree.hpp"

int main() {
    CartesianTree<int> t({3, 1, 4});
    assert(t.root == 1 && t.left[1] == 0 && t.right[1] == 2);
}
```
