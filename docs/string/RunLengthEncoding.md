---
title: "RunLengthEncoding"
documentation_of: //src/string/RunLengthEncoding.hpp
---

## RunLengthEncoding

```cpp
std::vector<std::pair<char, int>> RunLengthEncoding(const std::string& s)
```

同じ文字が連続する区間を左から順に `{文字, 連続回数}` の組に変換します。空文字列なら空列を返します。

**制約**

- 文字列長は $0 \le N \le 10^8$

**計算量**

- 文字列長を $N$ として $\Theta(N)$ 時間
- 出力する区間数を $K$ として、出力は $\Theta(K)$ 空間

## 使用例

```cpp
#include "src/string/RunLengthEncoding.hpp"

int main() {
    auto runs = RunLengthEncoding("aaabbc");
    assert(runs.size() == 3 && runs[0].first == 'a' && runs[0].second == 3);
}
```
