---
title: "Manacher"
documentation_of: //src/string/Manacher.hpp
---

## manacher(s)

```cpp
std::vector<int> manacher(const S& s)
```

各中心での最長回文の長さを返します。`len[2*i]` は文字 $i$ が中心、`len[2*i + 1]` は文字 $i$ と $i + 1$ の間が中心です。空文字列の結果は空列です。

**制約**

- 列の型 `S` は `size()` と添字アクセスに対応する
- 列の長さは $0 \le N \le 10^8$
- 要素の等値を比較できる

**計算量**

- 要素の比較 $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較が定数時間の場合は $\Theta(N)$ 時間
- 出力を含めて $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/string/Manacher.hpp"

int main() {
    auto len = manacher("abba");
    assert(len[3] == 4 && len[2] == 1);
}
```
