---
title: "HashMap"
documentation_of: //src/data-structure/HashMap.hpp
---

整数をキーにする連想配列です。キーと値を配列にまとめて格納し、衝突した場合は次の位置から順に探します。空き状態をキーと別に管理するため、負数、$0$、型の最小値・最大値も使えます。

| 型 | キーの型 | 値の型 |
| --- | --- | --- |
| `HashMapInt<T>` | `int` | `T`（既定値は `int`） |
| `HashMapll<T>` | `long long` | `T`（既定値は `long long`） |
| `HashMap<Key, T>` | $64$ bit 以下の整数型 `Key` | `T` |

実行ごとにシードを変え、キーに加えてから SplitMix64 の混合処理を行います。あらかじめ用意された入力で衝突が特定の位置に集中しにくくなります。最悪計算量の保証が必要な場合は `std::map` を使ってください。

以下では要素数を $N$、表のスロット数を $B$ とします。値の構築、コピー、移動、破棄は定数時間とし、期待計算量はハッシュ値が独立かつ一様に分布すると仮定したものです。

## コンストラクタ、reserve(count)

```cpp
HashMap<Key, T> m(int count = 0)
void m.reserve(int count)
```

空の表を作ります。`count` は再配置せずに格納したいキーの個数です。個数の上限が分かるときは先に指定すると、途中の再配置を省けます。`reserve(count)` は表を縮小しません。

スロット数は $8$ 以上の $2$ のべき乗で、負荷率が $1/2$ を超える前に表を拡張します。例えば $20$ 万要素を予約すると $524288$ スロットを確保します。$1$ スロットは `std::optional<std::pair<const Key, T>>` です。値が大きいときは、表には添字だけを入れ、値を別の配列に持つとメモリを節約できます。

**制約**

- $0 \le N,\mathrm{count} \le 10^8$
- `T` はムーブ構築可能

**計算量**

- 構築は $\Theta(B)$ 時間、$\Theta(B)$ 空間
- `reserve(count)` は拡張後のスロット数を $B'$ として expected $O(B')$ 時間。拡張しない場合は $\Theta(1)$ 時間

## contains(key), count(key), find(key), get(key, fallback)

```cpp
bool m.contains(Key key)
int m.count(Key key)
iterator m.find(Key key)
T m.get(Key key, T fallback = T())
```

キーを追加せずに、キーの有無や対応する値を調べます。

`contains(key)` はキーの有無、`count(key)` は $0$ または $1$ を返します。`find(key)` は該当要素のイテレータを返し、見つからなければ `end()` を返します。`get(key, fallback)` は値のコピーを返し、見つからなければ `fallback` を返します。

**計算量**

- expected $O(1)$ 時間、最悪 $O(N)$ 時間

## `m[key]`、insert(x), `try_emplace(key, args...)`, insert_or_assign(key, value), erase(key)

```cpp
T& m[key]
std::pair<iterator, bool> m.insert(value_type x)
std::pair<iterator, bool> m.try_emplace(Key key, Args&&... args)
std::pair<iterator, bool> m.insert_or_assign(Key key, T value)
bool m.erase(Key key)
```

キーを指定して要素を追加・更新・削除します。

`m[key]` は値への参照を返します。キーがなければ値を `T()` で初期化して追加します。

`insert({key, value})` と `try_emplace(key, args...)` はキーがないときだけ挿入します。`try_emplace(key, args...)` は引数から値を構築します。`insert_or_assign(key, value)` は既存の値も上書きします。いずれも対象のイテレータと新規挿入かどうかを返します。

`erase(key)` はキーを削除できたときに `true` を返します。削除した場所を通って探索される要素を前に詰めます。

**計算量**

- 挿入と更新は amortized expected $O(1)$ 時間
- 削除は expected $O(1)$ 時間、最悪 $O(N)$ 時間

## size(), empty(), begin(), end(), clear()

`size()` は要素数、`empty()` は表が空かどうかを返します。`begin()` と `end()` で全要素を走査できます。`clear()` は領域を保持したまま表を空にします。

走査順は実行ごとに変わり得ます。表の拡張と `clear()` で全イテレータと参照が無効になります。`erase(key)` では削除・移動した要素のイテレータと参照が無効になります。

**計算量**

- `size()` と `empty()` は $\Theta(1)$ 時間
- 全走査と `clear()` は $\Theta(B)$ 時間

## 使用例

```cpp
#include "src/data-structure/HashMap.hpp"

int main() {
    HashMapInt<> freq;
    for (int x : {3, -1, 3, 0}) ++freq[x];
    assert(freq.get(3) == 2);
    assert(freq.get(5) == 0 && !freq.contains(5));

    HashMapll<int> index(200000);
    index[1LL << 50] = 7;
    index[LLONG_MIN] = 8;
    assert(index.get(-1, -1) == -1);
    if (auto it = index.find(LLONG_MIN); it != index.end()) ++it->second;
    assert(index.get(LLONG_MIN) == 9);
    index.erase(LLONG_MIN);
}
```
