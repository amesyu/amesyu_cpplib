---
title: "Eertree"
documentation_of: //src/string/Eertree.hpp
---

文字列に含まれる回文を管理します。節点番号 $0$ と $1$ はそれぞれ長さ $-1$ と $0$ の根です。`size()` は異なる空でない回文の個数を返します。

各節点では [CharTransitions](CharTransitions.hpp.html) を使い、存在する遷移だけを文字順に並べて二分探索します。ヌル文字を含むすべての `char` 値を扱えます。計算量では文字の種類数を固定します。

## コンストラクタ

```cpp
Eertree t
Eertree t(std::string_view s)
```

空文字列または長さ $N$ の文字列 `s` から構築します。

**制約**

- 文字列長は $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## add(c)

```cpp
int t.add(char c)
```

文字を末尾に加え、最長の回文接尾辞に対応する節点番号を返します。

**制約**

- 追加後の文字列長は $1 \le N \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## 節点の参照 t[v]

```cpp
const Eertree::Node& t.operator[](int v) const
```

根以外の節点について、`t[v].len` は回文の長さ、`t[v].link` は自身を除く最長の回文接尾辞の節点番号です。`t[v].occ` は節点 $v$ が最長の回文接尾辞になった回数で、回文の総出現回数とは限りません。

`t[v].next` は `std::map` ではなく `CharTransitions` です。`next.at(c)` で両端に文字 `c` を加えた回文の節点番号を取得できます。長さ $-1$ の根からは長さ $1$ の回文に遷移します。

**制約**

- $0 \le v < \mathrm{size}()+2$
- 未登録の遷移を `at(c)` で参照すると `std::out_of_range` を投げる
- `add(c)` で節点への参照が無効になることがある

**計算量**

- 節点の参照は $\Theta(1)$ 時間

## counts()

```cpp
std::vector<int> t.counts() const
```

各回文の出現回数を節点番号順に返します。空でない回文の出現回数は添字 $2$ 以降に格納されます。

**計算量**

- 節点数 $V$ に対し $\Theta(V)$ 時間

## 使用例

```cpp
#include "src/string/Eertree.hpp"

int main() {
    Eertree t("ab");
    int v = t.add('a');
    assert(t.size() == 3 && t[v].len == 3);
    assert(t[t[0].next.at('b')].next.at('a') == v);
    assert(t.counts()[v] == 1);
}
```
