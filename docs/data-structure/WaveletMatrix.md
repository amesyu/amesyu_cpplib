---
title: "WaveletMatrix"
documentation_of: //src/data-structure/WaveletMatrix.hpp
---

静的な配列の区間内で順位や頻度を求めます。入力長を $N$、異なる値の数を $\sigma$ とします。

## コンストラクタ

```cpp
WaveletMatrix<T> wm(const std::vector<T>& a)
```

配列 `a` で初期化します。

**制約**

- $0 \le N \le 5\times 10^6$
- 要素の大小と等値を比較できる

**計算量**

- $\Theta(N\log N)$ 時間
- 圧縮用の配列に $O(N)$ 空間、各段のビット列と補助表に合計 $O(N\log \sigma)$ ビット

## get(p)

```cpp
T wm.get(int p)
```

位置 $p$ の値を返します。

**制約**

- $0 \le p < N$

**計算量**

- $\Theta(\log \sigma)$ 時間

## kth_smallest(l, r, k), kth_largest(l, r, k)

```cpp
T wm.kth_smallest(int l, int r, int k)
T wm.kth_largest(int l, int r, int k)
```

区間 $[l,r)$ の要素のうち、小さい方または大きい方から $k$ 番目（0-indexed）の値を返します。

**制約**

- $0 \le l \le r \le N$
- 順位指定では $0 \le k < r-l$

**計算量**

- $\Theta(\log \sigma)$ 時間

## range_freq(l, r, b), range_freq(l, r, a, b)

```cpp
int wm.range_freq(int l, int r, const T& b)
int wm.range_freq(int l, int r, const T& a, const T& b)
```

区間 $[l,r)$ の要素のうち、$3$ 引数では値が $b$ 未満のものの個数を、$4$ 引数では値が $[a,b)$ に入るものの個数を返します。

**制約**

- $0 \le l \le r \le N$
- `range_freq(l, r, a, b)` では $a \le b$

**計算量**

- $\Theta(\log \sigma)$ 時間

## 使用例

```cpp
#include "src/data-structure/WaveletMatrix.hpp"

int main() {
    WaveletMatrix<int> wm({5, -1, 2, 2});
    assert(wm.kth_smallest(0, 4, 1) == 2);
    assert(wm.range_freq(0, 4, 2, 5) == 2);
}
```
