---
title: "CharTransitions"
documentation_of: //src/string/CharTransitions.hpp
---

[Trie](Trie.hpp.html) と [Eertree](Eertree.hpp.html) で使う、文字から遷移先の節点番号への対応表です。登録済みの組だけを `char` の昇順に並べて保持します。登録数を $D$ とすると、空間は $O(D)$ です。

## insert(symbol, target)

```cpp
std::pair<int, bool> edges.insert(char symbol, int target)
```

未登録の文字なら遷移先を登録して `{target, true}` を返します。登録済みなら遷移先を変更せず、既存の節点番号と `false` を返します。追加によってイテレータや参照が無効になることがあります。

**計算量**

- $O(D)$ 時間

## at(symbol), contains(symbol), count(symbol), find(symbol), lower_bound(symbol)

```cpp
const int& edges.at(char symbol) const
bool edges.contains(char symbol) const
std::size_t edges.count(char symbol) const
auto edges.find(char symbol) const
auto edges.lower_bound(char symbol) const
```

`at(symbol)` は遷移先を返します。未登録なら `std::out_of_range` を投げます。`contains(symbol)` は登録の有無を、`count(symbol)` は $0$ または $1$ を返します。

`find(symbol)` は指定した文字、`lower_bound(symbol)` は指定した文字以上で最小の文字を指すイテレータを返します。該当する文字がなければ `end()` を返します。範囲 for 文で `{文字, 遷移先}` を順に参照できます。

**計算量**

- 検索は $O(\log D)$ 時間
- `size()`、`empty()`、`begin()`、`end()` は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/string/CharTransitions.hpp"

int main() {
    CharTransitions edges;
    edges.insert('b', 3);
    edges.insert('a', 5);
    auto [target, inserted] = edges.insert('b', 7);
    assert(!inserted && target == 3);
    assert(edges.begin()->first == 'a' && edges.at('b') == 3);
}
```
