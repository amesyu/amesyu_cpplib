---
title: "Doubling"
documentation_of: //src/technique/Doubling.hpp
---

遷移を繰り返したときの到達先と、重みの積を求めます。

頂点数を $N$ とします。`U` は `unsigned long long` です。[`monoid::Monoid`](../monoid/Monoid.hpp.html) を満たす型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。

計算量は、これら $2$ 種類のオラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## コンストラクタ

```cpp
Doubling<M> d(const std::vector<int>& next, const std::vector<S>& value, U max_steps)
```

遷移先 `next` と重み `value` から、最大 $K$ 回の遷移を前計算します。$K$ は `max_steps` の値です。

**制約**

- $0 \le N \le 2\times 10^6$
- $0 \le K \le 2^{64}-1$
- `next` と `value` の長さはともに $N$
- $0 \le i < N$ に対して $0 \le \mathrm{next}[i] < N$
- `M::op(a, b)` は結合則を満たす
- `M::e()` はその単位元
- 途中の積が `M::S` に収まる

**計算量**

- $O(N\log K)$ 時間、$\Theta(N\log K)$ 空間

## jump(v, k), prod(v, k)

```cpp
std::pair<int, S> d.jump(int v, U k)
S d.prod(int v, U k)
```

`jump(v, k)` は $v$ から $k$ 回遷移した後の頂点と重みの積を、`prod(v, k)` は積のみを返します。

**制約**

- $0 \le v < N$
- $0 \le k \le K$

**計算量**

- どちらも $O(\log k)$ 時間

## 使用例

```cpp
#include "src/technique/Doubling.hpp"
#include "src/monoid/Sum.hpp"

int main() {
    Doubling<monoid::Sum<long long>> d({1, 2, 0}, {1, 2, 3}, 100);
    auto [v, sum] = d.jump(0, 4);
    assert(v == 1 && sum == 7);
}
```
