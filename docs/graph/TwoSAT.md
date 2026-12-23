---
title: "TwoSAT"
documentation_of: //src/graph/TwoSAT.hpp
---

変数の個数を $N$、節の個数を $M$ とします。空間は $\Theta(N+M)$ です。

## コンストラクタ

```cpp
TwoSAT sat(int N)
```

変数 $N$ 個、節 $0$ 個の論理式を作ります。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## add_clause(i, f, j, g)

```cpp
void sat.add_clause(int i, bool f, int j, bool g)
```

`x[i] == f` または `x[j] == g` という節を追加します。

**制約**

- $0 \le i,j < N$
- 追加後の節数は $1 \le M \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## satisfiable()

```cpp
bool sat.satisfiable()
```

すべての節を満たす割り当てが存在するとき `sat.satisfiable() = true` です。

**計算量**

- $\Theta(N+M)$ 時間

## answer()

```cpp
std::vector<bool> sat.answer()
```

すべての節を満たす割り当てを $1$ つ返します。

**制約**

- 最後の節追加後に `sat.satisfiable() = true` を確認済み

**計算量**

- $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/graph/TwoSAT.hpp"

int main() {
    TwoSAT ts(2);
    ts.add_clause(0, true, 0, true);
    ts.add_clause(0, false, 1, true);
    assert(ts.satisfiable());
    assert(ts.answer()[0] && ts.answer()[1]);
}
```
