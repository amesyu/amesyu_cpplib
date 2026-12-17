---
title: "Trie (重複可, 文字列・接頭辞の個数)"
documentation_of: //src/string/Trie.hpp
---

`insert(s)` は文字列を 1 個追加し、末尾の節点番号を返します。`count(s)` は完全一致の個数、`prefix_count(s)` は s で始まる登録文字列の個数です。`find(s)` は経路が存在しないとき -1 を返します。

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
