---
title: "Interval Set (整数の区間集合・順位・前後の値)"
documentation_of: //src/data-structure/IntervalSet.hpp
---

`IntervalSet<T>` は整数の集合を半開区間 `[l, r)` の列として管理します。重なる区間も隣接する区間もすべて結合します。座標型 `T` の既定値は `long long` です。区間の番号は左から **0 始まり** で、更新後の区間列に対して決まります。

| 操作 | 戻り値 |
| --- | --- |
| `contains(x)` | x が集合に含まれるか |
| `get(x)` | x を含む区間の両端を `optional<pair<T, T>>` で返す |
| `index(x)` | x を含む区間の番号。含まれないときは -1 |
| `kth(k)` | 左から k 番目の区間の両端。`0 <= k < size()` が必要 |
| `add(l, r)` / `insert(l, r)` | `[l, r)` を追加し、新たに含まれた整数の個数を返す |
| `erase(l, r)` | `[l, r)` を削除し、実際に除いた整数の個数を返す |
| `prev(x)` / `next(x)` | 集合のうち x 未満の最大値 / x より大きい最小値を `optional<T>` で返す |
| `size()` / `covered()` / `empty()` | 区間数 / 含まれる整数の総数 / 空かどうか |

`get`、`prev`、`next` は該当するものがなければ `std::nullopt` を返します。`covered` と更新時の増減数は `std::make_unsigned_t<T>` です。空区間の追加・削除は 0 を返します。

区間数を m とすると、空間は O(m)、`size`、`covered`、`empty` は O(1)、他の問い合わせは O(log(m + 2)) です。更新で既存の k 区間を取り除くときは O((k + 1) log(m + 2)) です。各更新で作る区間は最大 2 個なので、空集合から Q 回の操作は合計 O(Q log(Q + 1)) です。順位の管理には GNU libstdc++ の PBDS を使います。

## 使用例

```cpp
#include "src/data-structure/IntervalSet.hpp"

int main() {
    IntervalSet<int> s;
    auto a = s.add(2, 6);
    auto b = s.add(5, 9);
    assert(a == 4 && b == 3 && s.size() == 1);
    auto removed = s.erase(4, 7);  // [2, 4), [7, 9)
    assert(removed == 3 && s.covered() == 4);
    assert(!s.contains(4) && s.index(7) == 1);
    assert(s.get(8) == s.kth(1));
    assert(s.prev(7) == 3 && s.next(3) == 7);
}
```
