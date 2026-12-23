---
title: "CompressHelper"
documentation_of: //src/data-structure/CompressHelper.hpp
---

座標圧縮を行います。入力長を $N$、異なる値の数を $M$、比較と等値判定の時間の上限を $C$ とします。

## コンストラクタ

```cpp
CompressHelper<T> c(std::vector<T> v)
```

`v` を昇順に並べて重複を除きます。

**制約**

- 入力長は $0 \le N \le 10^8$
- 要素の大小と等値を比較できる

**計算量**

- $O(CN\log N)$ 時間。比較と等値判定が定数時間の場合は $\Theta(N\log N)$ 時間

## get(x), teg(k)

```cpp
int c.get(const T& x)
T c.teg(int k)
```

`get(x)` は $x$ 以上の最初の値の添字を、存在しなければ $M$ を返します。`teg(k)` は添字 $k$ に対応する元の値を返します。

**制約**

- `teg(k)` では $0 \le k < M$

**計算量**

- `get(x)` は $O(C\log M)$ 時間。比較が定数時間の場合は $\Theta(\log M)$ 時間
- `teg(k)` は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/CompressHelper.hpp"

int main() {
    CompressHelper<int> xs({30, -2, 30, 8});
    assert(xs.size() == 3);
    assert(xs.get(9) == 2 && xs.teg(2) == 30);
}
```
