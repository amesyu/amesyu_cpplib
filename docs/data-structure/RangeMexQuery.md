---
title: "RangeMexQuery"
documentation_of: //src/data-structure/RangeMexQuery.hpp
---

静的な配列の区間ごとに、現れない最小の非負整数を求めます。

## コンストラクタ

```cpp
RangeMexQuery rmq(const std::vector<int>& a)
```

長さ $N$ の配列をコピーします。負の要素も使えます。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## add(l, r)

```cpp
int rmq.add(int l, int r)
```

区間 $[l,r)$ を登録し、0-indexed のクエリ番号を返します。

**制約**

- $0 \le l \le r \le N$
- 登録後のクエリ数は $1 \le Q \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## run()

```cpp
std::vector<int> rmq.run()
```

すべてのクエリの答えを登録順に返します。

**計算量**

- クエリ数を $Q$ として $\Theta((N+Q)\log N)$ 時間、$\Theta(N+Q)$ 空間

## 使用例

```cpp
#include "src/data-structure/RangeMexQuery.hpp"

int main() {
    RangeMexQuery mex({0, 2, 1, 0});
    mex.add(0, 2);
    mex.add(0, 3);
    assert((mex.run() == std::vector<int>{1, 3}));
}
```
