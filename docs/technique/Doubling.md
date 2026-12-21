---
title: "Doubling"
documentation_of: //src/technique/Doubling.hpp
---

遷移を繰り返したときの到達先と重みの積を求めます。`U` は `unsigned long long` です。頂点数を $N$、`op` 1 回の時間の上限を $C$ とします。値のコピーと `e()` は定数時間とします。

## コンストラクタ

```cpp
Doubling<M> d(const std::vector<int>& next, const std::vector<S>& value, U max_steps)
```

遷移先 `next` と重み `value` から、最大 $K$ 回の遷移を前計算します。$K$ は `max_steps` の値です。

**制約**

- $0 \le N \le 10^8$
- $0 \le K \le 2^{64}-1$
- `next` と `value` の長さはともに $N$
- $0 \le i < N$ に対して $0 \le \mathrm{next}[i] < N$
- `op` は結合則を満たす
- 途中の積が `M::S` に収まる

**計算量**

- $O(CN\log K)$ 時間、$\Theta(N\log K)$ 空間。演算が定数時間の場合は $\Theta(N\log K)$ 時間
- $K \le 1$ の場合は時間・空間ともに $\Theta(N)$

## jump, prod

```cpp
std::pair<int, S> d.jump(int v, U k)
S d.prod(int v, U k)
```

`jump` は $v$ から $k$ 回遷移した後の頂点と重みの積を、`prod` は積のみを返します。

**制約**

- $0 \le v < N$
- $0 \le k \le K$

**計算量**

- $O(\log k+C\cdot\operatorname{popcount}(k))$ 時間。演算が定数時間の場合は $\Theta(\log k)$ 時間
- $k=0$ の場合は $\Theta(1)$ 時間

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
