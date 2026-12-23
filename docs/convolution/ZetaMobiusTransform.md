---
title: "ZetaMobiusTransform"
documentation_of: //src/convolution/ZetaMobiusTransform.hpp
---

添字を集合のビットマスクとみなし、長さ $N$ の配列をその場で更新します。

## subset_zeta_transform(a), superset_zeta_transform(a)

```cpp
void subset_zeta_transform(std::vector<T>& a)
void superset_zeta_transform(std::vector<T>& a)
```

各集合 $S$ について、`subset_zeta_transform(a)` は $S$ の部分集合の値の総和を、`superset_zeta_transform(a)` は $S$ の上位集合の値の総和を求めます。

**制約**

- $N=0$ または $N=2^k \le 10^8$（整数 $0 \le k$）

**計算量**

- $\Theta(N\log N)$ 時間、$\Theta(1)$ 追加空間

## subset_mobius_transform(a), superset_mobius_transform(a)

```cpp
void subset_mobius_transform(std::vector<T>& a)
void superset_mobius_transform(std::vector<T>& a)
```

それぞれ部分集合、上位集合についてのゼータ変換を元に戻します。

**制約**

- $N=0$ または $N=2^k \le 10^8$（整数 $0 \le k$）
- `T` で減算ができる

**計算量**

- $\Theta(N\log N)$ 時間、$\Theta(1)$ 追加空間

## 使用例

```cpp
#include "src/convolution/ZetaMobiusTransform.hpp"

int main() {
    std::vector<int> a{1, 2, 3, 4};
    subset_zeta_transform(a);
    assert(a[3] == 10);
    subset_mobius_transform(a);
    assert(a[3] == 4);
}
```
