---
title: "WildcardPatternMatching"
documentation_of: //src/string/WildcardPatternMatching.hpp
---

## wildcard_pattern_matching

```cpp
std::vector<bool> wildcard_pattern_matching(std::string_view text, std::string_view pattern, char wildcard = '?')
```

`wildcard_pattern_matching(text, pattern)` は各開始位置 $i$ からパターンが一致する場合に限り `ans[i] = true` となる列を返します。両方の文字列で `?` が任意の 1 文字に一致します。第 3 引数で記号を変更できます。バイト単位で照合します。パターンがテキストより長ければ空列を返し、パターンが空の場合は全 $N+1$ 箇所で `ans[i] = true` となる列を返します。

**制約**

- テキスト長は $0 \le N \le 10^8$
- パターン長は $0 \le M \le 2^{31}-1$
- $33 \le M \le N$ のとき $N+M-1 \le 2^{25}$
- ワイルドカード自身を通常の文字として照合することはできない

**計算量**

- $N < M$ の場合は $\Theta(1)$ 時間・空間
- $M \le N$ かつ $M \le 32$ の場合は $\Theta(N)$ 時間
- $M \le N$ かつ $33 \le M$ の場合は $\Theta(N\log N)$ 時間
- $M \le N$ の場合は $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/string/WildcardPatternMatching.hpp"

int main() {
    auto ok = wildcard_pattern_matching("abac", "a?");
    assert(ok.size() == 3 && ok[0] && !ok[1] && ok[2]);
}
```
