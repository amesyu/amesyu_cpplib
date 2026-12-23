---
title: "RandomGenerator"
documentation_of: //src/random/RandomGenerator.hpp
---

乱数列やランダムな順列を生成します。シードを指定すると、同じ乱数列を再現できます。

## コンストラクタ

```cpp
RandomGenerator gen{}
RandomGenerator gen(std::uint64_t seed)
```

`seed` を省略すると、現在時刻と生成回数からシードを決めます。同じ `seed` を指定すると、同じ乱数列が先頭から始まります。

複数のテストケースで乱数列の続きを使うには、ループの外で生成器を $1$ 回だけ作ります。

**制約**

- `seed` を指定する場合は $1 \le \mathrm{seed}$

## gen(), uniform(l, r)

```cpp
std::uint64_t gen()
T gen.uniform(T l, T r)
```

`gen()` は $0$ 以外の $64$ ビット符号なし整数、`uniform(l, r)` は半開区間 $[l,r)$ 内の整数を返します。

**制約**

- `uniform(l, r)` では $l < r$
- `T` は `char` や `bool` を含む整数型

**計算量**

- `gen()` は $\Theta(1)$ 時間、`uniform(l, r)` は expected $\Theta(1)$ 時間

## permutation(N)

```cpp
std::vector<int> gen.permutation(int N)
```

$0$ から $N-1$ までのランダムな順列を返します。

**制約**

- $0 \le N \le 10^8$

**計算量**

- expected $\Theta(N)$ 時間、出力を含めて $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/random/RandomGenerator.hpp"

int main() {
    RandomGenerator rng;
    int x = rng.uniform(1, 7);
    assert(1 <= x && x <= 6);
    auto p = rng.permutation(10);
    assert(p.size() == 10);
}
```
