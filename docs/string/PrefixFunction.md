---
title: "PrefixFunction"
documentation_of: //src/string/PrefixFunction.hpp
---

## prefix_function(s)

```cpp
std::vector<int> prefix_function(const S& s)
std::vector<int> prefix_function(const char* s)
```

KMP 法で使う prefix function を返します。戻り値の `pi[i]` は、先頭 $i+1$ 要素からなる列の接頭辞と接尾辞が一致する最大の長さです。ただし、その列自身は除きます。
すなわち $0 \le k \le i$ かつ $s[0,k)=s[i+1-k,i+1)$ を満たす最大の $k$ です。
戻り値の長さは入力と同じです。入力が空列なら空列を返します。

**制約**

- 列の長さは $0 \le N \le 10^8$
- 列の型 `S` は `size()` と添字アクセスに対応する
- C 文字列の場合は、最初のヌル文字までの長さを $N$ とする (ヌル文字は含めない)
- 要素の等値を比較できる

**計算量**

- 要素の比較 $1$ 回の時間の上限を $C$ として $O(CN)$ 時間
- 比較が定数時間の場合は $\Theta(N)$ 時間
- 出力を含めて $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/string/PrefixFunction.hpp"

int main() {
    assert((prefix_function("ababa") == std::vector<int>{0, 0, 1, 2, 3}));
    assert((prefix_function(std::vector<int>{1, 1, 1}) == std::vector<int>{0, 1, 2}));
}
```
