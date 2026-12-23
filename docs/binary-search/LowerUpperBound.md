---
title: "LowerUpperBound"
documentation_of: //src/binary-search/LowerUpperBound.hpp
---

## lower_bound_index(a, x, comp), upper_bound_index(a, x, comp)

```cpp
int lower_bound_index(const Range& a, const T& x, Compare comp = {})
int upper_bound_index(const Range& a, const T& x, Compare comp = {})
```

`comp` が既定の `std::less<>` の場合、`lower_bound_index(a, x, comp)` は $x$ 以上、`upper_bound_index(a, x, comp)` は $x$ より大きい最初の要素の添字を返します。該当する要素がなければ列の長さを返します。

**制約**

- `a` はランダムアクセス可能
- `comp` に従ってソート済み
- 列の長さは $0 \le N$

**計算量**

- 比較回数は $\Theta(\log N)$ 回
- `comp(x, y)` $1$ 回の時間の上限を $C$ として $O(C \log N)$ 時間
- 比較が定数時間の場合は $\Theta(\log N)$ 時間

## 使用例

```cpp
#include "src/binary-search/LowerUpperBound.hpp"

int main() {
    std::vector<int> a{1, 2, 2, 5};
    assert(lower_bound_index(a, 2) == 1);
    assert(upper_bound_index(a, 2) == 3);
}
```
