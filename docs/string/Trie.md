---
title: "Trie"
documentation_of: //src/string/Trie.hpp
---

`Trie t` に文字列を登録します。文字の種類数は固定とします。文字列の長さを $M$、節点数を $V$ とすると、空間は $\Theta(V)$ です。空文字列の処理は $\Theta(1)$ 時間です。

各節点では [CharTransitions](CharTransitions.hpp.html) を使い、存在する遷移だけを文字順に並べて二分探索します。ヌル文字を含むすべての `char` 値を扱えます。

## insert(s)

```cpp
int t.insert(std::string_view s)
```

文字列を $1$ 個追加し、末尾の節点番号を返します。同じ文字列を複数回追加すると、同じ節点番号を返し、登録回数が増えます。空文字列の節点番号は $0$ です。

**制約**

- 文字列長は $0 \le M \le 10^8$
- 登録後の節点数は $1 \le V \le 10^8$

**計算量**

- amortized $\Theta(M)$ 時間

## find(s), count(s), prefix_count(s), size()

```cpp
int t.find(std::string_view s) const
int t.count(std::string_view s) const
int t.prefix_count(std::string_view s) const
int t.size() const
```

`find(s)` は $s$ に対応する節点番号を返します。経路が存在しなければ $-1$ を返します。`count(s)` は完全一致の個数、`prefix_count(s)` は $s$ で始まる登録文字列の個数を返します。`size()` は重複を含む登録文字列の総数を返します。

**制約**

- 文字列長は $0 \le M \le 10^8$

**計算量**

- `find(s)`、`count(s)`、`prefix_count(s)` は $O(M)$ 時間
- `size()` は $\Theta(1)$ 時間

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
