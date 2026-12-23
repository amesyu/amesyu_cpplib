---
title: "ZAlgorithm"
documentation_of: //src/string/ZAlgorithm.hpp
---

## z_algorithm(s)

```cpp
std::vector<int> z_algorithm(const S& s)
```

`z_algorithm(s)` は各 $i$ について、列全体と $i$ から始まる接尾辞の最長共通接頭辞長を求めます。空列の場合は空列を返します。それ以外では `z[0]` は列の長さです。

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
#include "src/string/ZAlgorithm.hpp"

int main() {
    auto z = z_algorithm("ababa");
    assert((z == std::vector<int>{5, 0, 3, 0, 1}));
}
```
