---
title: "RollingHashMonoid"
documentation_of: //src/string/RollingHashMonoid.hpp
---

文字列のハッシュ値と長さを組にして管理します。`left + right` で $2$ つの文字列の連結、`block.pow(k)` で同じ文字列を $k$ 個連結した結果を求めます。連結後の文字列そのものは作りません。

[RollingHash](RollingHash.hpp.html) と基数・法・文字の符号化を共有します。ハッシュ値は同じ実行中に限って比較できます。異なる文字列でも衝突する可能性があります。

## コンストラクタ

```cpp
RollingHashMonoid()
explicit RollingHashMonoid(char symbol)
explicit RollingHashMonoid(std::string_view text)
RollingHashMonoid(long long hash, long long length)
```

順に、空文字列、$1$ 文字、文字列、計算済みのハッシュ値と長さから構築します。既存の `RollingHash rh` からは `RollingHashMonoid(rh.get(l, r), r - l)` で変換できます。

$1$ 文字や文字列からの暗黙変換はできません。例えば $1$ 文字から構築するときは `RollingHashMonoid h('a');` と書きます。

**制約**

- `text` の長さは $0 \le N \le 10^8$
- 計算済みの値を渡す場合は、同じ実行中の `RollingHash` と同じ方式で計算したハッシュ値と、対応する文字列の長さを指定する
- $0 \le \mathrm{hash} < 2^{61}-1$、$0 \le \mathrm{length} \le 2^{63}-1$。空文字列のハッシュ値は $0$

**計算量**

- 文字列からの構築は $\Theta(N)$ 時間、それ以外は $\Theta(1)$ 時間
- 各オブジェクトは `long long` 型の値を $2$ 個だけ保持する

## hash(), size()、比較

```cpp
long long value.hash() const
long long value.size() const
left == right
left != right
```

`hash()` はハッシュ値、`size()` は文字列の長さを返します。`==` は長さとハッシュ値がともに等しい場合に `true` を返します。

**計算量**

- いずれも $\Theta(1)$ 時間

## rolling_hash_power(exponent)

```cpp
long long rolling_hash_power(long long exponent)
```

基数を $B$、法を $P=2^{61}-1$ として $B^{\mathrm{exponent}} \bmod P$ を返します。前計算の上限は $L=10^6$ です。

初めて $0$ 以上 $L$ 以下の指数が必要になったとき、$B^0$ から $B^L$ までを一度だけ前計算します。表は `RollingHashMonoid` と `RollingHashPrefix` の全インスタンスで共有します。あらかじめ初期化したい場合は `rolling_hash_power(0)` を呼びます。

**制約**

- $0 \le \mathrm{exponent} \le 2^{63}-1$

**計算量**

- 前計算は $\Theta(L)$ 時間、$\Theta(L)$ 空間
- 指数 $d \le L$ なら前計算後は $\Theta(1)$ 時間
- $d > L$ なら表を拡張せず、繰り返し二乗法で $\Theta(\log d)$ 時間、$\Theta(1)$ 追加空間

以下の計算量には初回の前計算を含めません。指数 $d$ に対する累乗の取得時間を $T(d)$ とします。

## 連結、RollingHashMonoid::op(left, right), RollingHashMonoid::e()

```cpp
left + right
left += right
RollingHashMonoid::op(left, right)
RollingHashMonoid::e()
```

`+` と `RollingHashMonoid::op(left, right)` は左の文字列の末尾に右の文字列を連結した結果を返します。`+=` は左辺を更新します。右の文字列の長さを $d$、左右のハッシュ値を $h_l,h_r$ とすると、連結後のハッシュ値は $(h_l B^d + h_r) \bmod P$ です。

`RollingHashMonoid::e()` は空文字列を表す単位元です。`RollingHashMonoid::S` は `RollingHashMonoid` 自身で、[SegmentTree](../segment-tree/SegmentTree.hpp.html) などにそのまま渡せます。連結には順序があるため、左右を入れ替えることはできません。

**制約**

- 連結後の長さが $2^{63}-1$ を超えると `std::overflow_error` を投げる

**計算量**

- 連結は $O(T(d))$ 時間、$\Theta(1)$ 追加空間
- `RollingHashMonoid::e()` は $\Theta(1)$ 時間

## pow(k)

```cpp
RollingHashMonoid block.pow(long long k) const
```

`block` を $k$ 個連結した結果を返します。`pow(0)` は空文字列、`pow(1)` は元の値を返します。

元の長さを $d$ とすると、最初に $B^d$ を $1$ 回だけ求めます。その後はハッシュ値と基数の累乗を同時に更新しながら、ブロックの長さを $2$ 倍ずつにします。途中で長さが $L$ を超えても、各段階で累乗を求め直す必要はありません。

**制約**

- $0 \le k \le 2^{63}-1$
- $dk > 2^{63}-1$ の場合は `std::overflow_error` を投げる

**計算量**

- $O(T(d)+\log k)$ 時間、$\Theta(1)$ 追加空間

## RollingHashPrefix(text), get(l, r), size()

```cpp
explicit RollingHashPrefix(std::string_view text = {})
RollingHashMonoid prefix.get(int l, int r) const
int prefix.size() const
```

文字列の先頭からのハッシュ値だけを前計算し、基数の累乗には共有表を使います。`get(l, r)` は半開区間 $[l,r)$ の部分文字列を `RollingHashMonoid` として返します。`size()` は文字列長を返します。

**制約**

- 文字列長は $0 \le N \le 10^8$
- $0 \le l \le r \le N$

**計算量**

- 構築は時間・空間ともに $\Theta(N)$
- `get(l, r)` は $O(T(r-l))$ 時間、`size()` は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/string/RollingHashMonoid.hpp"
#include "src/segment-tree/SegmentTree.hpp"

int main() {
    using Hash = RollingHashMonoid;
    RollingHashPrefix prefix("abcdef");
    auto block = prefix.get(0, 2) + prefix.get(4, 6);
    assert(block == Hash("abef"));
    assert(block.pow(3) == Hash("abefabefabef"));

    auto huge = Hash("ab").pow(1'000'000'000'000LL);
    assert(huge.size() == 2'000'000'000'000LL);
    assert(Hash("ab") + huge == huge + Hash("ab"));

    segtree<Hash> tree(std::vector<Hash>{Hash('a'), Hash('b'), Hash('c')});
    tree.set(1, Hash("xy"));
    assert(tree.prod(0, 3) == Hash("axyc"));
}
```
