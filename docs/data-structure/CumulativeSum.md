---
title: "CumulativeSum"
documentation_of: //src/data-structure/CumulativeSum.hpp
---

$1$ 次元の累積和を扱います。

## コンストラクタ

```cpp
CumulativeSum<T> s(int N)
CumulativeSum<T> s(const std::vector<U>& a)
```

長さ $N$ のゼロ列または配列 `a` の累積和を前計算します。

**制約**

- $0 \le N \le 10^8$
- 累積和と区間和が `T` に収まる

**計算量**

- 時間・空間ともに $\Theta(N)$

## prefixsum(r), prod(l, r)

```cpp
T s.prefixsum(int r)
T s.prod(int l, int r)
```

`prefixsum(r)` は $[0,r)$、`prod(l, r)` は $[l,r)$ の和を返します。

**制約**

- `prefixsum(r)` では $0 \le r \le N$
- `prod(l, r)` では $0 \le l \le r \le N$

**計算量**

- $\Theta(1)$ 時間

## ring_prod(l, r)

```cpp
T s.ring_prod(int l, int r)
```

配列を環状とみなした区間和を返します。$l>r$ の場合は $[l,N)$ と $[0,r)$ の和を返します。$l=r$ の場合は $0$ を返します。

**制約**

- $0 \le l,r \le N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/CumulativeSum.hpp"

int main() {
    CumulativeSum<> s(std::vector<int>{1, 3, 5, 7});
    assert(s.prod(1, 3) == 8);
    assert(s.ring_prod(3, 1) == 8);
}
```
