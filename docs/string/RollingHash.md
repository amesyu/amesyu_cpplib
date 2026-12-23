---
title: "RollingHash"
documentation_of: //src/string/RollingHash.hpp
---

法 $2^{61}-1$ の多項式ハッシュで等長の部分文字列を比較します。異なる文字列でもハッシュ値が一致する可能性があります。

部分文字列のハッシュ値だけを定数時間で求める場合は `RollingHash`、文字列の連結や繰り返しも扱う場合は [RollingHashMonoid](RollingHashMonoid.hpp.html) を使えます。

## コンストラクタ

```cpp
RollingHash rh
RollingHash rh(std::string_view s)
```

長さ $N$ の文字列の先頭からのハッシュ値と、基数の累乗を前計算します。構築後は元の文字列を保持する必要はありません。引数を省略すると空文字列を扱います。

基数は初回にランダムに選び、同じプログラムの実行中はすべてのインスタンスで共有します。別の文字列から作ったインスタンス間でも比較できますが、実行をまたいでハッシュ値を使い回すことはできません。従来の固定基数 `B1`、`B2` は廃止し、基数は `RollingHash::base()`、法は `RollingHash::MOD` で取得できます。

**制約**

- 文字列長は $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## get(l, r), size()

```cpp
long long rh.get(int l, int r) const
int rh.size() const
```

`get(l, r)` は半開区間 $[l,r)$ のハッシュ値を $0$ 以上 $2^{61}-1$ 未満の整数で返します。空区間の値は $0$ です。各文字は `unsigned char` に変換して $1$ を足し、左から順に「現在の値に基数を掛けて文字の値を足す」ことで計算します。`size()` は文字列長を返します。

**制約**

- $0 \le l \le r \le N$

**計算量**

- $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/string/RollingHash.hpp"

int main() {
    RollingHash h("abcabc");
    assert(h.get(0, 3) == h.get(3, 6));
    RollingHash other("abc");
    assert(h.get(3, 6) == other.get(0, other.size()));
}
```
