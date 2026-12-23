---
title: "BinarySearch"
documentation_of: //src/binary-search/BinarySearch.hpp
---

整数の区間で、`f(x) = true` となる範囲の境界を求めます。

## binary_search(ok, ng, f)

```cpp
T binary_search(T ok, T ng, const F& f)
```

`ok` から `ng` に向かって最後に `f(x) = true` となる整数 $x$ を返します。両端では `f(x)` を評価しないため、`f(x)` の定義域外の値も番兵として指定できます。$\mathrm{ok} > \mathrm{ng}$ でも使えます。

**制約**

- `T` は `bool` 以外の整数型
- `ok != ng`
- `f(ok) = true` とみなす
- `f(ng) = false` とみなす
- `f(x)` は同じ引数に対して同じ値を返す
- `ok` から `ng` へ向かう順に `f(x)` が単調に `true` から `false` に変化する

**計算量**

- $N = \lvert \mathrm{ok} - \mathrm{ng} \rvert$ とすると、判定回数は $\Theta(\log N)$ 回
- $1$ 回の判定に $O(f(x))$ 時間かかるとき、全体で $O(f(x)\log N)$ 時間（$x$ は判定に使うデータの大きさ）
- 判定が定数時間の場合は $\Theta(\log N)$ 時間

## max_right(l, r, f)

```cpp
T max_right(T l, T r, F f)
```

閉区間 $[l,r]$ で `f(x) = true` となる最大の整数 $x$ を返します。

**制約**

- `T` は `bool` 以外の整数型
- $l \le r$
- `f(l) = true`
- `f(x)` は同じ引数に対して同じ値を返す
- $l \le x < y \le r$ で `f(x) = false` のとき `f(y) = false`

**計算量**

- $N = r - l + 1$ とすると、判定回数は $\Theta(\log N)$ 回
- $1$ 回の判定に $O(f(x))$ 時間かかるとき、全体で $O(f(x)\log N)$ 時間
- 判定が定数時間の場合は $\Theta(\log N)$ 時間

## 使用例

```cpp
#include "src/binary-search/BinarySearch.hpp"

int main() {
    auto f = [](int x) { return x * x <= 50; };
    assert(binary_search(0, 10, f) == 7);
    assert(max_right(0, 6, f) == 6);
}
```
