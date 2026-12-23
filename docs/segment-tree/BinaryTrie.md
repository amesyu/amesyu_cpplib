---
title: "BinaryTrie"
documentation_of: //src/segment-tree/BinaryTrie.hpp
---

非負整数の多重集合を管理します。`Bits` を $B$、`std::numeric_limits<T>::digits` を $D$ とします。

同時に保持する異なる値の個数の最大値を $K$ とすると、空間は $O(BK)$ です。

## コンストラクタ

```cpp
BinaryTrie<T, Bits> t
```

空の多重集合を作ります。

**制約**

- $1 \le B \le D$
- $BK \le 10^8$

## insert(x, N), erase(x, N)

```cpp
void t.insert(T x, int N = 1)
void t.erase(T x, int N = 1)
```

$x$ を $N$ 個追加または削除します。

**制約**

- $0 \le x < 2^B$
- `insert(x, N)` では $1 \le N \le (2^{31}-1)-\mathrm{size}()$
- `erase(x, N)` では $1 \le N \le \mathrm{count}(x)$

**計算量**

- amortized $\Theta(B)$ 時間

## count(x), contains(x)

```cpp
int t.count(T x)
bool t.contains(T x)
```

$x$ の個数と、$x$ が含まれるかをそれぞれ返します。

**計算量**

- $\Theta(B)$ 時間

## xor_all(x)

```cpp
void t.xor_all(T x)
```

すべての要素を $x$ との XOR に置き換えます。

**制約**

- $0 \le x < 2^B$

**計算量**

- $\Theta(1)$ 時間

## kth_smallest(k, bias), kth_largest(k, bias)

```cpp
T t.kth_smallest(int k, T bias = 0)
T t.kth_largest(int k, T bias = 0)
```

各要素と `bias` の XOR のうち、小さい方または大きい方から $k$ 番目（0-indexed）の値を返します。

**制約**

- $0 \le \mathrm{bias} < 2^B$
- $0 \le k < \mathrm{size}()$

**計算量**

- $\Theta(B)$ 時間

## min_xor(x), max_xor(x)

```cpp
T t.min_xor(T x = 0)
T t.max_xor(T x = 0)
```

各要素と $x$ の XOR の最小値、最大値をそれぞれ返します。

**制約**

- $0 \le x < 2^B$
- 多重集合が空でない

**計算量**

- $\Theta(B)$ 時間

## lower_bound(x, bias), upper_bound(x, bias)

```cpp
int t.lower_bound(T x, T bias = 0)
int t.upper_bound(T x, T bias = 0)
```

各要素と `bias` の XOR が $x$ 未満、$x$ 以下の個数をそれぞれ返します。

**制約**

- $0 \le \mathrm{bias} < 2^B$

**計算量**

- $\Theta(B)$ 時間

## 使用例

```cpp
#include "src/segment-tree/BinaryTrie.hpp"

int main() {
    BinaryTrie<unsigned, 30> trie;
    trie.insert(5, 2);
    trie.insert(2);
    assert(trie.min_xor(4) == 1);
    trie.xor_all(4);
    assert(trie.count(1) == 2 && trie.kth_largest(0) == 6);
    trie.erase(1, 2);
}
```
