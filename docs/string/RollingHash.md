---
title: "RollingHash"
documentation_of: //src/string/RollingHash.hpp
---

等長部分文字列の比較に使えます。異なる部分文字列でも衝突する可能性があります。

## コンストラクタ

```cpp
RollingHash rh(const std::string& s)
```

長さ $N$ の文字列のハッシュを前計算します。

**制約**

- 文字列長は $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## get

```cpp
long long rh.get(int l, int r)
```

部分文字列 $[l,r)$ の 2 基数のハッシュをまとめて返します。

**制約**

- $0 \le l \le r \le N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/string/RollingHash.hpp"

int main() {
    RollingHash h("abcabc");
    assert(h.get(0, 3) == h.get(3, 6));
}
```
