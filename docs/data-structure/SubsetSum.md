---
title: "SubsetSum"
documentation_of: //src/data-structure/SubsetSum.hpp
---

非負整数を $1$ 個ずつオンラインに追加しながら、部分和として作れる値の判定と、その値を作る要素の復元を行います。

追加した要素を順に $a_0,a_1,\ldots$ とし、添字は 0-indexed とします。現在の要素数を $N$、総和を $S$ とします。各要素は高々 $1$ 回使えます。

## コンストラクタ

```cpp
SubsetSum s
```

要素のない状態から始めます。作れる和は $0$ だけです。

**計算量**

- 時間・空間ともに $\Theta(1)$

## add(x)

```cpp
void s.add(int x)
```

要素 `x` を末尾に追加します。

**制約**

- $0 \le x$
- 追加後の要素数と総和が $N,S \le 10^8$

**計算量**

- amortized $O(1+x)$ 時間。空の状態から $N$ 個追加して総和が $S$ になるまでの合計は $O(N+S)$ 時間で、要素がすべて正なら $O(S)$ 時間
- 保持するデータは $\Theta(N+S)$ 空間

## contains(s)

```cpp
bool s.contains(long long s) const
```

`contains(s)` は、追加済みの要素から和が `s` になる部分集合を選べるかを返します。空集合も選べるので `contains(0)` は常に `true` です。負の値や総和を超える値には `false` を返します。

**計算量**

- $\Theta(1)$ 時間

## restore(s)

```cpp
std::vector<int> s.restore(int s) const
```

`restore(s)` は、和が `s` になる要素の添字を $1$ 組、昇順に返します。$s=0$ なら空列です。

**制約**

- `contains(s)` が `true`

**計算量**

- 返す列の長さを $K$ として $\Theta(K)$ 時間

## size(), sum()

```cpp
int s.size() const
int s.sum() const
```

`size()` は要素数 $N$、`sum()` は総和 $S$ を返します。

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/SubsetSum.hpp"

int main() {
    SubsetSum s;
    s.add(3);
    s.add(5);
    assert(s.contains(8) && !s.contains(7));
    s.add(4);
    assert(s.contains(7));
    assert((s.restore(7) == std::vector<int>{0, 2}));
}
```

$3, 5$ では $7$ を作れず、$4$ を追加すると $3+4=7$ を作れます。

## 仕組み

正の要素だけを考え、先頭 $i$ 個で作れる和の集合を $U_i$、$i$ 個目で初めて作れる和の集合を $D_i=U_i\setminus U_{i-1}$ とします。先頭 $i-1$ 個の総和を $M$、$i-1$ 個目と $i$ 個目の要素を $b,x$ とします。

$D_i$ を公差 $b$ の極大な等差数列に分けると、$U_{i-1}$ の対称性 $t\in U_{i-1}\Leftrightarrow M-t\in U_{i-1}$ から、各初項はある $p\in D_{i-1}$ によって $p+b$ または $M+x-p$ と表せます。この $2|D_{i-1}|$ 個の候補から数列を伸ばせば、$D_i$ を $O(|D_{i-1}|+|D_i|)$ 時間で求められます。$D_i$ は互いに素なので、合計は $O(N+S)$ 時間です。

各和には初めて作れたときの要素を記録します。その要素を引いた和はより前の要素だけで作れるため、順にたどると復元できます。

## 参考

- [[Tutorial] Integer Subset Sum in O(S)](https://codeforces.com/blog/entry/160077)（Um_nik）
