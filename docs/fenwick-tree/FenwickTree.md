---
title: "FenwickTree"
documentation_of: //src/fenwick-tree/FenwickTree.hpp
---

長さ $N$ の数列に対する加算と区間和を扱います。`FenwickTree` は一点加算、`ExFenwickTree` は区間加算に対応します。

## コンストラクタ

```cpp
FenwickTree<T> bit(int N)
FenwickTree<T> bit(const std::vector<U>& a)
ExFenwickTree<T> bit(int N)
```

長さを指定すると全要素を $0$ にします。配列を指定するとその内容で初期化します。

**制約**

- $0 \le N \le 10^8$
- 和と差が `T` に収まる
- `ExFenwickTree` では加算値と添字の積も `T` に収まる

**計算量**

- 長さ指定・配列指定ともに $\Theta(N)$ 時間、$\Theta(N)$ 空間

## add(p, x), set(p, x), add(l, r, x)

```cpp
void bit.add(int p, T x)        // FenwickTree
void bit.set(int p, T x)        // FenwickTree
void bit.add(int l, int r, T x) // ExFenwickTree
```

`add(p, x)` は位置 $p$ に、`add(l, r, x)` は半開区間 $[l,r)$ の各要素に $x$ を加算します。`set(p, x)` は位置 $p$ に $x$ を代入します。

**制約**

- 一点更新では $0 \le p < N$
- 区間加算では $0 \le l \le r \le N$

**計算量**

- $\Theta(\log N)$ 時間

## get(r), sum(l, r)

```cpp
T bit.get(int r)
T bit.sum(int l, int r)
```

それぞれ $[0,r)$、$[l,r)$ の総和を返します。空区間の和は $0$ です。

**制約**

- `get(r)` では $0 \le r \le N$
- `sum(l, r)` では $0 \le l \le r \le N$

**計算量**

- $\Theta(\log N)$ 時間

## 使用例

```cpp
#include "src/fenwick-tree/FenwickTree.hpp"

int main() {
    FenwickTree<long long> bit(4);
    bit.add(1, 7);
    assert(bit.sum(0, 2) == 7);
    ExFenwickTree<long long> range(4);
    range.add(1, 4, 3);
    assert(range.sum(0, 3) == 6);
}
```
