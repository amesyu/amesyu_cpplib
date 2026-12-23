---
title: "RunLengthEncoding"
documentation_of: //src/string/RunLengthEncoding.hpp
---

## rle(s), RunLengthEncoding(s)

```cpp
std::vector<std::pair<T, int>> rle(const S& s)
std::vector<std::pair<T, int>> RunLengthEncoding(const S& s)
```

同じ要素が連続する区間を左から順に `{値, 連続回数}` の組に変換します。空列なら空列を返します。どちらの関数も `std::string`、`std::vector` などの列や C 文字列を受け取ります。`T` は列の要素型で、C 文字列の場合は `char` です。

**制約**

- 列の長さは $0 \le N \le 10^8$
- 列の型 `S` は `value_type` を持ち、範囲 for 文で走査できる
- C 文字列の場合は、最初のヌル文字までの長さを $N$ とする (ヌル文字は含めない)
- 要素をコピーでき、等値を比較できる

**計算量**

- 要素の比較・コピー $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較・コピーが定数時間の場合は $\Theta(N)$ 時間
- 出力する区間数を $K$ として、出力を含めて $\Theta(K)$ 空間

## 使用例

```cpp
#include "src/string/RunLengthEncoding.hpp"

int main() {
    auto runs = RunLengthEncoding("aaabbc");
    assert(runs.size() == 3 && runs[0].first == 'a' && runs[0].second == 3);
    auto numbers = rle(std::vector<int>{2, 2, -1, 2});
    assert((numbers == std::vector<std::pair<int, int>>{ {2, 2}, {-1, 1}, {2, 1}}));
}
```
