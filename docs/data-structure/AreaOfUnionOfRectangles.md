---
title: "AreaOfUnionOfRectangles"
documentation_of: //src/data-structure/AreaOfUnionOfRectangles.hpp
---

`AreaOfUnionOfRectangles<T> a` で長方形の和集合の面積を求めます。

## add(l, d, r, u)

```cpp
void a.add(T l, T d, T r, T u)
```

左下が $(l,d)$、右上が $(r,u)$ の長方形を登録します。幅または高さが $0$ なら無視します。

**制約**

- $l \le r$ かつ $d \le u$

**計算量**

- amortized $\Theta(1)$ 時間

## run()

```cpp
T a.run()
```

重なる部分を一度だけ数えた面積を返します。

**制約**

- 長方形数は $0 \le N \le 10^8$
- 長さ・面積とその計算途中の値が `T` に収まる

**計算量**

- 長方形数 $N$ に対して $\Theta(N\log N)$ 時間、$\Theta(N)$ 空間

## IntervalUnion(x), add_interval(l, r), rem_interval(l, r), count_cover()

```cpp
IntervalUnion<T> s(std::vector<T> x)
void s.add_interval(T l, T r)
void s.rem_interval(T l, T r)
T s.count_cover()
```

`IntervalUnion<T>` は、あらかじめ全端点を渡して構築し、`add_interval(l, r)` と `rem_interval(l, r)` で半開区間を更新します。`count_cover()` は被覆長を返します。

**制約**

- $l \le r$
- 端点数は $0 \le M \le 10^8$
- 両端点が登録済み
- 削除後も各地点の被覆数が非負

**計算量**

- 端点数を $M$ として、構築は $\Theta(M \log M)$ 時間
- 区間の追加・削除は $\Theta(\log M)$ 時間
- `count_cover()` は $\Theta(1)$ 時間

## 使用例

```cpp
#include "src/data-structure/AreaOfUnionOfRectangles.hpp"

int main() {
    AreaOfUnionOfRectangles<long long> rects;
    rects.add(0, 0, 2, 2);
    rects.add(1, 1, 3, 3);
    assert(rects.run() == 7);
}
```
