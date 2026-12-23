---
title: "SuffixArray"
documentation_of: //src/string/SuffixArray.hpp
---

入力長を $N$ とします。要素の比較は定数時間とします。

## suffix_array(s), suffix_array(a, upper), suffix_array(a)

```cpp
std::vector<int> suffix_array(const std::string& s)
std::vector<int> suffix_array(const std::vector<int>& a, int upper)
std::vector<int> suffix_array(const std::vector<T>& a)
```

空でない接尾辞を辞書順に並べ、その開始位置の列を返します。

**制約**

- $0 \le N \le 10^8$
- 上限を指定する場合は $0 \le \mathrm{upper} \le 10^8$
- $0 \le a_i \le \mathrm{upper}$
- 一般の列では要素の大小と等値を比較できる

**計算量**

- 文字列では $\Theta(N)$ 時間
- 上限を指定した整数列では $O(N+\mathrm{upper})$ 時間
- 一般の列では $\Theta(N\log N)$ 時間

## lcp_array(s, sa), lcp_array(a, sa)

```cpp
std::vector<int> lcp_array(const std::string& s, const std::vector<int>& sa)
std::vector<int> lcp_array(const std::vector<T>& a, const std::vector<int>& sa)
```

接尾辞配列で隣り合う接尾辞の最長共通接頭辞長を順に返します。

**制約**

- $0 \le N \le 10^8$
- `lcp_array(s, sa)` の `sa` は同じ列 `s` から作った接尾辞配列

**計算量**

- $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/string/SuffixArray.hpp"

int main() {
    std::string s = "aba";
    auto sa = suffix_array(s);
    assert((sa == std::vector<int>{2, 0, 1}));
    assert((lcp_array(s, sa) == std::vector<int>{1, 0}));
}
```

## 参考

- [AtCoder Library の string.hpp](https://github.com/atcoder/ac-library/blob/master/atcoder/string.hpp)（CC0 1.0）を一部改変して使用しています。
