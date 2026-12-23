---
title: "IntervalSet"
documentation_of: //src/data-structure/IntervalSet.hpp
---

`IntervalSet<T>` は整数の集合を半開区間 `[l, r)` の列として管理します。重なる区間も隣接する区間もすべて結合します。座標型 `T` の既定値は `long long` です。区間の番号は左から **0-indexed** で、更新後の区間列に対して決まります。

区間数を $M$ とすると空間は $\Theta(M)$ です。`Interval` は `std::pair<T, T>`、`Count` は `std::make_unsigned_t<T>` です。

## コンストラクタ

```cpp
IntervalSet<T> s
```

空集合を作ります。

**制約**

- `T` は `bool` 以外の整数型
- GNU libstdc++ の PBDS が必要

## add(l, r), insert(l, r), erase(l, r)

```cpp
Count s.add(T l, T r)
Count s.insert(T l, T r)
Count s.erase(T l, T r)
```

`add(l, r)` と `insert(l, r)` は $[l,r)$ を追加し、新たに含まれた整数の個数を返します。`erase(l, r)` は $[l,r)$ を削除し、実際に除いた整数の個数を返します。

**制約**

- $l \le r$
- 更新後の区間数は $0 \le M \le 10^8$

**計算量**

- 更新で $K$ 区間を取り除く場合は $O(K\log M)$ 時間
- 空集合から $Q$ 回の操作は合計 $O(Q\log Q)$ 時間

## contains(x), get(x), index(x)

```cpp
bool s.contains(T x)
std::optional<Interval> s.get(T x)
int s.index(T x)
```

`contains(x)` は $x$ が含まれるかを返します。`get(x)` は $x$ を含む区間、`index(x)` はその番号を返します。存在しなければそれぞれ `std::nullopt`、$-1$ を返します。

**計算量**

- $\Theta(\log M)$ 時間

## kth(k)

```cpp
Interval s.kth(int k)
```

左から $k$ 番目（0-indexed）の区間を返します。

**制約**

- `kth(k)` では $0 \le k < \mathrm{size}()$

**計算量**

- $\Theta(\log M)$ 時間

## prev(x), next(x)

```cpp
std::optional<T> s.prev(T x)
std::optional<T> s.next(T x)
```

集合のうち $x$ 未満の最大値、$x$ より大きい最小値をそれぞれ返します。存在しなければ `std::nullopt` を返します。

**計算量**

- $\Theta(\log M)$ 時間

## size(), covered(), empty()

```cpp
int s.size()
Count s.covered()
bool s.empty()
```

区間数、含まれる整数の総数、集合が空かどうかをそれぞれ返します。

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
