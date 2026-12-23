---
title: "LIS"
documentation_of: //src/technique/LIS.hpp
---

## lis(a, strict)

```cpp
std::vector<int> lis(const S& a, bool strict = true)
std::vector<int> lis(const char* a, bool strict = true)
```

最長増加部分列を $1$ つ復元し、元の列における 0-indexed の添字を昇順に並べて返します。
`strict = true` なら狭義増加、`false` なら広義増加 (非減少) の部分列を求めます。空列に対しては空列を返します。

**制約**

- 列の長さは $0 \le N \le 10^8$
- 列の型 `S` は `size()` と添字アクセスに対応する
- C 文字列の場合は、最初のヌル文字までの長さを $N$ とする (ヌル文字は含めない)
- 要素の `<` は狭義弱順序を定める

**計算量**

答えの長さを $K$ とします。$K \le 1$ の場合は、各要素の処理に必要な比較は高々 $1$ 回です。

- 要素の比較 $1$ 回の時間の上限を $C$ として $O(CN\log K)$ 時間
- 比較が定数時間の場合は $O(N\log K)$ 時間
- $O(N)$ 追加空間

## 使用例

```cpp
#include "src/technique/LIS.hpp"

int main() {
    std::vector<int> values{3, 1, 2, 2, 4};
    auto indices = lis(values);
    assert(indices.size() == 3 && values[indices[1]] == 2);
    assert((lis(values, false) == std::vector<int>{1, 2, 3, 4}));
}
```
