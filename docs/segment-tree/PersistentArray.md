---
title: "PersistentArray"
documentation_of: //src/segment-tree/PersistentArray.hpp
---

更新前の配列を残したまま新しい版を作れます。

## コンストラクタ

```cpp
PersistentArray<T> a(int N = 0, T x = T{})
PersistentArray<T> a(const std::vector<T>& v)
```

長さ $N$ で全要素が $x$ の配列、または `v` のコピーを作ります。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 時間・空間ともに $\Theta(N)$

## set, get

```cpp
PersistentArray<T> a.set(int p, T x)
T a.get(int p)
```

`set` は位置 $p$ だけを $x$ に変更した版を返します。`get` はこの版の位置 $p$ の値を返します。

**制約**

- $0 \le p < N$

**計算量**

- どちらも $\Theta(\log N)$ 時間
- `set` の追加空間は $\Theta(\log N)$

## 使用例

```cpp
#include "src/segment-tree/PersistentArray.hpp"

int main() {
    PersistentArray<int> a(4, 0);
    auto b = a.set(2, 7);
    assert(a.get(2) == 0 && b.get(2) == 7);
}
```
