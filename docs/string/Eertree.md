---
title: "Eertree"
documentation_of: //src/string/Eertree.hpp
---

文字列に含まれる回文を管理します。節点番号 0 と 1 は根です。`size()` は異なる空でない回文の個数を返します。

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

## add

```cpp
int t.add(char c)
```

文字を末尾に加え、最長の回文接尾辞に対応する節点番号を返します。

**制約**

- 追加後の文字列長は $1 \le N \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## counts

```cpp
std::vector<int> t.counts()
```

各回文の出現回数を節点番号順に返します。

**計算量**

- 節点数 $V$ に対し $\Theta(V)$ 時間

## 使用例

```cpp
#include "src/string/Eertree.hpp"

int main() {
    Eertree t("ab");
    int v = t.add('a');
    assert(t.size() == 3 && t[v].len == 3);
    assert(t.counts()[v] == 1);
}
```
