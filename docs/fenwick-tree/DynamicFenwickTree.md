---
title: "Dynamic Fenwick Tree (オンラインの一点更新・区間和・境界探索)"
documentation_of: //src/fenwick-tree/DynamicFenwickTree.hpp
---

`DynamicFenwickTree<T, Index> bit(lo, hi)` は整数座標 `[lo, hi)` 上の疎な配列を管理します。初期値はすべて 0 で、座標の事前登録は不要です。`bit(n)` なら `[0, n)`、引数を省略すると `[0, numeric_limits<Index>::max())` です。両方の型の既定値は `long long` です。

| 操作 | 意味 |
| --- | --- |
| `add(p, x)` / `set(p, x)` | 座標 p に x を加算 / 代入 |
| `get(r)` | 通常の `FenwickTree` と同じく `[lo, r)` の和 |
| `sum(l, r)` | `[l, r)` の和 |
| `max_right(l, g)` | `g(sum(l, r))` が真となる最大の r |
| `min_left(r, g)` | `g(sum(l, r))` が真となる最小の l |
| `key_count()` | 一度でも更新した座標数。値が 0 に戻っても残ります |

境界探索では `g(0)` が真で、区間を伸ばすと判定が単調に真から偽へ変わることが必要です。条件を満たし続ける場合はそれぞれ hi、lo を返します。和や差分が `T` で表せるようにしてください。

## 計算量

更新した異なる座標数を K とすると、空間は O(K + 1)、`key_count()` は O(1)、それ以外の操作は O(log(K + 2)) です。最大座標の大きさによらず、Q 回の操作は合計 O(Q log(Q + 1)) です。

最大 32 分岐の木で座標順を保ちます。葉は座標ごとの値、内部ノードは子ごとの和を小さな Fenwick 木に格納します。満杯のブロックを半分に分割するので、挿入時の配列の移動はブロック内で済みます。境界探索は各ブロックで Fenwick 木の二分探索を行い、該当する子に降ります。

## 使用例

```cpp
#include "src/fenwick-tree/DynamicFenwickTree.hpp"

int main() {
    constexpr long long p = 1LL << 50;
    DynamicFenwickTree<> bit(-10, p + 10);
    bit.add(-3, 2);
    bit.set(p, 5);
    assert(bit.get(0) == 2 && bit.sum(0, p + 1) == 5);
    assert(bit.max_right(-10, [](long long s) { return s <= 2; }) == p);
    assert(bit.min_left(p + 1, [](long long s) { return s <= 5; }) == -2);
}
```
