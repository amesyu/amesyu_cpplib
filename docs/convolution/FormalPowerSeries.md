---
title: "FormalPowerSeries"
documentation_of: //src/convolution/FormalPowerSeries.hpp
---

`FPS` は `FormalPowerSeries<Mint>` を表します。定数項 $a_0$ から順に係数を並べます。空列は零級数とみなします。既定の係数型は `ModInt<998244353>` です。法を固定し、入力の項数を $M$、計算する項数を $N$ とします。2 列の演算では $M$ を長い方の項数とします。

`pre` 以外では精度を省略するか `-1` を渡すと、入力と同じ項数を使います。

**制約**

- 法 $P$ は奇素数
- `inv`, `log`, `exp`, `pow`, `sqrt` の精度は $0 \le N < P$
- 入力の項数は $0 \le M \le 10^8$
- 級数の積は [Convolution の入力条件](Convolution.hpp.html) を満たす

## pre

```cpp
FPS f.pre(int N)
```

先頭 $N$ 項を返します。不足分は 0 で埋めます。

**制約**

- $0 \le N \le 10^8$

**計算量**

- $\Theta(N)$ 時間

## 加減算, 乗算

```cpp
f + g
f - g
f * c
f * g
```

級数の和・差・定数倍・積を返します。`c` は `Mint` 型の定数です。

係数型が `ModInt<998244353>` で積が $2^{23}$ 項以下の場合は [Convolution998244353](Convolution998244353.hpp.html) を使います。それ以外の場合は [Convolution](Convolution.hpp.html) を使います。

**計算量**

- 加減算と定数倍は $\Theta(M)$ 時間
- 空でない級数の積は短い方が 32 項以下の場合は $\Theta(M)$、それ以外は $\Theta(M\log M)$ 時間

## diff, integral

```cpp
FPS f.diff()
FPS f.integral()
```

微分と積分を返します。積分の定数項は 0 です。

**制約**

- `integral` では $M < P$

**計算量**

- $\Theta(M)$ 時間

## inv, log, exp

```cpp
FPS f.inv(int N = -1)
FPS f.log(int N = -1)
FPS f.exp(int N = -1)
```

逆数、形式的対数、形式的指数関数の先頭 $N$ 項を返します。

**制約**

- $1 \le N$ の場合の定数項 $a_0$ は以下の条件を満たす
  - `inv` では $a_0 \ne 0$
  - `log` では $a_0 = 1$
  - `exp` では $a_0 = 0$

**計算量**

- $\Theta(N\log N)$ 時間

## pow

```cpp
FPS f.pow(long long k, int N = -1)
```

$f^k$ の先頭 $N$ 項を返します。

**制約**

- $0 \le k$

**計算量**

- $1 \le k$ の場合は $O(M+N\log N+\log k)$ 時間
- $k=0$ の場合は $\Theta(N)$ 時間

## sqrt

```cpp
FPS f.sqrt(int N = -1)
```

入力の平方根を 1 つ求め、その先頭 $N$ 項を返します。引数を省略すると $N=M$ となり、入力と同じ項数を返します。

最初の非零項の次数を $d$ とします。零級数の場合や $d \ge 2N$ の場合は、長さ $N$ の零列を返します。それ以外の場合、$d$ が奇数か、先頭の非零係数に平方根がなければ空列を返します。

$d=2s$ かつ $s<N$ のときは、$x^{2s}$ をくくり出し、残った級数の平方根を $N-s$ 項求めて $s$ 項分右にずらします。このため、入力の $x^{N+s-1}$ の係数まで参照し、不足する係数は 0 とみなします。

**計算量**

- $O(M+N\log N)$ 時間

## 使用例

```cpp
#include "src/convolution/FormalPowerSeries.hpp"

int main() {
    using FPS = FormalPowerSeries<>;
    FPS f{1, 1};
    auto g = f.pow(3, 4);
    assert((g == FPS{1, 3, 3, 1}));
    assert((f * f.inv(4)).pre(4) == FPS{1}.pre(4));
    assert((FPS{0, 0, 1, 1}.sqrt(2) == FPS{0, 1}));
}
```
