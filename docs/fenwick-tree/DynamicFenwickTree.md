---
title: "DynamicFenwickTree"
documentation_of: //src/fenwick-tree/DynamicFenwickTree.hpp
---

整数座標上の疎な配列の和を管理します。値型 `T` と整数キーの型 `Key` の既定値はともに `long long` です。以下では、保持する座標数を $K$ とします。使用する空間は $\Theta(K)$ です。

## コンストラクタ

```cpp
DynamicFenwickTree<T, Key> bit
DynamicFenwickTree<T, Key> bit(Key N)
DynamicFenwickTree<T, Key> bit(Key lo, Key hi)
```

対象を $[0,N)$ または $[\mathrm{lo},\mathrm{hi})$ とし、初期値をすべて $0$ とします。引数を省略したときの範囲は $[0,\mathrm{max}(\mathrm{Key}))$ です。$\mathrm{max}(\mathrm{Key})$ は `std::numeric_limits<Key>::max()` を表します。

**制約**

- 長さ指定では $0 \le N \le \mathrm{max}(\mathrm{Key})$
- 範囲指定では $\mathrm{lo} \le \mathrm{hi}$
- 和と差が `T` に収まる

**計算量**

- $\Theta(1)$ 時間

## add(p, x), set(p, x)

```cpp
void bit.add(Key p, T x)
void bit.set(Key p, T x)
```

`add(p, x)` は位置 $p$ に $x$ を加算し、`set(p, x)` は $x$ を代入します。

**制約**

- $\mathrm{lo} \le p < \mathrm{hi}$
- 更新後に保持する座標数は $K \le 10^8$

**計算量**

- $\Theta(\log K)$ 時間

## get(r), sum(l, r)

```cpp
T bit.get(Key r)
T bit.sum(Key l, Key r)
```

`get(r)` は $[\mathrm{lo},r)$、`sum(l, r)` は $[l,r)$ の和を返します。

**制約**

- `get(r)` では $\mathrm{lo} \le r \le \mathrm{hi}$
- `sum(l, r)` では $\mathrm{lo} \le l \le r \le \mathrm{hi}$

**計算量**

- $\Theta(\log K)$ 時間

## max_right(l, g), min_left(r, g)

```cpp
Key bit.max_right(Key l, G g)
Key bit.min_left(Key r, G g)
```

`max_right(l, g)` は `g(bit.sum(l, r)) = true` となる最大の $r$ を、`min_left(r, g)` は同じ条件を満たす最小の $l$ を返します。

**制約**

- `max_right(l, g)` では $\mathrm{lo} \le l \le \mathrm{hi}$
- `min_left(r, g)` では $\mathrm{lo} \le r \le \mathrm{hi}$
- `g(x)` は同じ引数に対して同じ値を返す
- `g(0) = true`
- `g(bit.sum(l, r)) = false` となる区間を広げても判定結果は `false`

**計算量**

- 判定 $1$ 回の時間の上限を $G$ とすると $O(G\log K)$ 時間。判定が定数時間の場合は $\Theta(\log K)$ 時間

## key_count()

```cpp
int bit.key_count()
```

保持している座標数を返します。値を $0$ に戻した座標も数えます。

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
