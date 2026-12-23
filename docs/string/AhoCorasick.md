---
title: "AhoCorasick"
documentation_of: //src/string/AhoCorasick.hpp
---

`AhoCorasick ac` で複数パターンの文字列検索を行います。文字の種類数を固定し、パターン数を $P$、合計長を $L$、最長パターン長を $H$、Trie の節点数を $V$ とします。

## add(s)

```cpp
int ac.add(std::string_view s)
```

パターンを登録し、0-indexed の登録番号を返します。同じ文字列も複数回登録できます。

**制約**

- 空文字列を許す
- 登録後のパターン数は $1 \le P \le 10^8$
- 登録後のパターンの合計長は $0 \le L \le 10^8$
- `build()` を呼ぶ前に登録する

**計算量**

- 全登録の合計で $\Theta(L+P)$ 時間

## build()

```cpp
void ac.build()
```

登録したパターンを検索できるようにします。

**計算量**

- $O(L)$ 時間

## move(v, c)

```cpp
int ac.move(int v, char c)
```

状態 $v$ から文字 $c$ を読んだ後の状態を返します。

**制約**

- $0 \le v < V$
- 根は $0$
- `build()` を実行済み

**計算量**

- 単発では $O(H)$ 時間。根から順に文字列を読む場合は $1$ 文字あたり amortized $\Theta(1)$ 時間

## count(text)

```cpp
std::vector<int> ac.count(std::string_view text)
```

各パターンの出現回数を登録順に返します。重なりも数えます。長さ $N$ のテキストに対し空文字列の出現回数は $N+1$ です。

**制約**

- テキスト長は $0 \le N \le 10^8$
- `build()` を実行済み

**計算量**

- $\Theta(N+V+P)$ 時間、$\Theta(V+P)$ 空間

## 使用例

```cpp
#include "src/string/AhoCorasick.hpp"

int main() {
    AhoCorasick ac;
    ac.add("a");
    ac.add("aa");
    ac.build();
    assert((ac.count("aaa") == std::vector<int>{3, 2}));
}
```
