---
title: "PrefixSumMultiset"
documentation_of: //src/data-structure/PrefixSumMultiset.hpp
---

要素を順序付きで管理し、重複を許します。要素数を $N$、比較 $1$ 回の時間の上限を $C$ とします。

## コンストラクタ

```cpp
PrefixSumMultiset<T, Compare> s(Compare comp = Compare())
PrefixSumMultiset<T, Compare> s(const PrefixSumMultiset<T, Compare>& other)
```

比較関数を指定して空の多重集合を作るか、既存の集合をコピーします。コピー後の変更は互いに影響しません。ムーブ後の元の集合は空になります。

**制約**

- 要素数は $0 \le N \le 10^8$
- `Compare` は狭義弱順序を定める
- 部分和が和の型に収まる

**計算量**

- コピーは時間・追加空間ともに $\Theta(N)$

## insert(x), erase(x)

```cpp
void s.insert(T x)
bool s.erase(T x)
```

`insert(x)` は $x$ を $1$ 個追加します。`erase(x)` は $x$ を $1$ 個削除し、削除できたかを返します。

**計算量**

- expected $O(C\log N)$ 時間

## lower_bound(x), upper_bound(x)

```cpp
int s.lower_bound(T x)
int s.upper_bound(T x)
```

既定の昇順では $x$ 未満、$x$ 以下の要素数をそれぞれ返します。

**計算量**

- expected $O(C\log N)$ 時間

## get(k), prefix_sum(k)

```cpp
T s.get(int k)
T s.prefix_sum(int k)
```

`get(k)` は $k$ 番目（0-indexed）の値を、`prefix_sum(k)` は先頭 $k$ 個の和を返します。

**制約**

- `get(k)` では $0 \le k < N$
- `prefix_sum(k)` では $0 \le k \le N$

**計算量**

- expected $O(\log N)$ 時間

## lower_bound_prefix_sum(target)

```cpp
int s.lower_bound_prefix_sum(T target)
```

先頭からの和が `target` 以上になる最小の個数を返します。届かなければ $N+1$ を返します。

**制約**

- `lower_bound_prefix_sum(target)` を使う場合は全要素が非負

**計算量**

- expected $O(\log N)$ 時間

## 使用例

```cpp
#include "src/data-structure/PrefixSumMultiset.hpp"

int main() {
    PrefixSumMultiset<long long> a;
    a.insert(5);
    a.insert(2);
    a.insert(2);
    assert(a.prefix_sum(2) == 4);
    assert(a.lower_bound_prefix_sum(6) == 3);
    auto b = a;
    b.erase(2);
    assert(a.size() == 3 && b.size() == 2);
}
```
