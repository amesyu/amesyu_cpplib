---
title: "Trie"
documentation_of: //src/string/Trie.hpp
---

`Trie t` に文字列を登録します。文字の種類数は固定とします。文字列の長さを $M$、節点数を $V$ とすると、空間は $\Theta(V)$ です。空文字列の処理は $\Theta(1)$ 時間です。

## insert

```cpp
int t.insert(std::string_view s)
```

文字列を 1 個追加し、末尾の節点番号を返します。

**制約**

- 文字列長は $0 \le M \le 10^8$
- 追加後の登録数と節点数はそれぞれ $2^{31}-1$ 以下

**計算量**

- amortized $\Theta(M)$ 時間

## find, count, prefix_count

```cpp
int t.find(std::string_view s)
int t.count(std::string_view s)
int t.prefix_count(std::string_view s)
```

`find` は $s$ に対応する節点番号を返します。経路が存在しなければ -1 を返します。`count` は完全一致の個数、`prefix_count` は $s$ で始まる登録文字列の個数を返します。

**制約**

- 文字列長は $0 \le M \le 10^8$

**計算量**

- $\Theta(M)$ 時間

## 使用例

```cpp
#include "src/string/Trie.hpp"

int main() {
    Trie t;
    t.insert("app");
    t.insert("apple");
    assert(t.count("app") == 1 && t.prefix_count("app") == 2);
}
```
