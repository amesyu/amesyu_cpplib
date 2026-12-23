---
title: "XorBasis"
documentation_of: //src/math/XorBasis.hpp
---

`XorBasis<T> b` は非負整数をビットベクトルとみなし、XOR で生成できる値の基底を管理します。ビット幅を $B$ とします。

## insert(x), contains(x)

```cpp
bool b.insert(T x)
bool b.contains(T x)
```

`insert(x)` は $x$ を追加して次元が増えたかを、`contains(x)` は $x$ が生成可能かを返します。

**制約**

- $0 \le x < 2^B$
- $B$ は `T` の符号を除いたビット数

**計算量**

- $\Theta(B)$ 時間

## min_xor(x), max_xor(x)

```cpp
T b.min_xor(T x)
T b.max_xor(T x = 0)
```

$x$ と生成可能な値との XOR の最小値、最大値をそれぞれ返します。

**制約**

- $0 \le x < 2^B$
- $B$ は `T` の符号を除いたビット数

**計算量**

- $\Theta(B)$ 時間

## merge(other)

```cpp
void b.merge(const XorBasis<T>& other)
```

相手の基底を $1$ 本ずつ追加します。

**計算量**

- $\Theta(B^2)$ 時間

## 使用例

```cpp
#include "src/math/XorBasis.hpp"

int main() {
    XorBasis<> b;
    b.insert(3);
    b.insert(6);
    assert(b.rank() == 2 && b.contains(5));
    assert(b.max_xor() == 6);
}
```
