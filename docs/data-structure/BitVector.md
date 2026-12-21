---
title: "BitVector"
documentation_of: //src/data-structure/BitVector.hpp
---

ビット列の特定の値の個数や位置を求めます。

## コンストラクタ

```cpp
BitVector bv(int N = 0)
```

全ビットを 0 に初期化します。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## set, get

```cpp
void bv.set(int i, bool b = true)
bool bv.get(int i)
```

`set` は位置 $i$ を $b$ に変更し、`get` は現在のビットを返します。

**制約**

- $0 \le i < N$

**計算量**

- $\Theta(1)$ 時間

## build

```cpp
void bv.build()
```

現在のビット列に対して `rank` と `select` を使えるようにします。

**計算量**

- $\Theta(N)$ 時間

## rank, select

```cpp
int bv.rank(int r, bool b = true)
int bv.select(int k, bool b = true)
```

`rank` は $[0,r)$ で $b$ に等しいビットの個数を返します。`select` は左から 0 始まりで $k$ 番目の $b$ の位置を返し、存在しなければ $N$ を返します。

**制約**

- `rank` では $0 \le r \le N$
- `select` では $0 \le k$
- 最後の更新後に `build()` を実行済み

**計算量**

- `rank` は $\Theta(1)$ 時間
- `select` は $\Theta(\log N)$ 時間

## 使用例

```cpp
#include "src/data-structure/BitVector.hpp"

int main() {
    BitVector b(10);
    b.set(2);
    b.set(8);
    b.build();
    assert(b.rank(8) == 1 && b.select(1) == 8);
    assert(b.rank(4, false) == 3);
}
```
