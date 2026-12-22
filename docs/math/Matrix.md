---
title: "Matrix"
documentation_of: //src/math/Matrix.hpp
---

`Matrix<T, add, mul, zero, one>` で半環の演算と単位元を指定できます。加算と乗算 1 回の時間の上限をそれぞれ $A$, $M$ とします。単位元の生成と値のコピーは定数時間とします。

## コンストラクタ

```cpp
Matrix<T> a(int H = 0, int W = 0)
Matrix<T> a(std::vector<std::vector<T>> v)
Matrix<T> Matrix<T>::identity(int N)
```

行数と列数を指定すると $H$ 行 $W$ 列の零行列を作ります。配列 `v` を指定するとその内容で初期化します。空の配列は $0$ 行 $0$ 列として扱います。`identity` は $N$ 次単位行列を返します。添字は `a[行][列]` の順です。

**制約**

- $0 \le H,W \le 10^8$
- $HW \le 10^8$
- 配列を指定する場合はすべての行の長さが等しい
- `identity` では $0 \le N \le 10^4$
- `add`, `mul`, `zero`, `one` は半環の演算と単位元を与える

**計算量**

- 行数・列数の指定または配列のコピーでは $1 \le H,W$ で $\Theta(HW)$ 時間。一方の次元だけが $0$ の場合は $\Theta(H+W)$ 時間
- 配列をムーブして渡す場合は $O(H)$ 時間
- `identity` は $\Theta(N^2)$ 時間
- $0$ 行 $0$ 列の行列の構築は $\Theta(1)$ 時間

## 加算, 乗算

```cpp
a + b
a * b
```

行列の和と積を返します。

**制約**

- 和では両行列の形が同じ
- 積では左の列数と右の行数が等しい

**計算量**

- $H\times W$ 行列同士の加算は $O(AHW)$ 時間。加算が定数時間の場合は $\Theta(HW)$ 時間
- $H\times W$ 行列と $W\times D$ 行列の積は正の各次元に対して $O((A+M)HWD)$ 時間。演算が定数時間の場合は $\Theta(HWD)$ 時間

## pow

```cpp
Matrix<T> a.pow(long long k)
```

$N$ 次正方行列の $k$ 乗を返します。0 乗は単位行列です。

**制約**

- `pow(k)` では正方行列かつ $0 \le k$

**計算量**

- $2 \le k$ の場合は $O((A+M)N^3\log k)$ 時間。演算が定数時間の場合は $\Theta(N^3\log k)$ 時間
- $k=0,1$ の場合は行列積を計算せず、$\Theta(N^2)$ 時間

## 使用例

```cpp
#include "src/math/Matrix.hpp"

int main() {
    Matrix<long long> a({ {1, 1}, {1, 0}});
    assert(a.pow(0)[0][1] == 0);
    assert(a.pow(1)[0][1] == 1);
    assert(a.pow(10)[0][1] == 55);
}
```
