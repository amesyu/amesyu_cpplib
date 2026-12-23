---
title: "DifferenceConstraints"
documentation_of: //src/graph/DifferenceConstraints.hpp
---

整数変数に対する差分制約問題 (牛ゲー) を解きます。$2$ 頂点を `(u, v)` の順に指定したとき、差は常に $x_v-x_u$ です。

## コンストラクタ

```cpp
DifferenceConstraints<Cost> dc(int N = 0)
```

変数 $x_0,\ldots,x_{N-1}$ と、値が常に $0$ の原点 $x_N$ を用意します。`dc.size()` と `dc.origin()` はともに $N$ を返します。原点も差分制約の頂点として使えます。

**制約**

- $0 \le N \le 10^8$
- 制約を辺に変換した後の辺数は $0 \le M \le 10^8$
- `Cost` は $64$ ビット以下の符号付き整数型 (既定は `long long`)

**計算量**

- $\Theta(1)$ 時間、$\Theta(1)$ 空間

## 制約の追加

| 操作 | 条件 |
| --- | --- |
| `dc.add_le(u, v, c)` | $x_v-x_u \le c$ |
| `dc.add_ge(u, v, c)` | $x_v-x_u \ge c$ |
| `dc.add_lt(u, v, c)` | $x_v-x_u < c$ |
| `dc.add_gt(u, v, c)` | $x_v-x_u > c$ |
| `dc.add_eq(u, v, c)` | $x_v-x_u=c$ |
| `dc.add_range(u, v, l, r)` | $l \le x_v-x_u \le r$ |
| `dc.add_upper_bound(v, c)` | $x_v \le c$ |
| `dc.add_lower_bound(v, c)` | $x_v \ge c$ |
| `dc.fix(v, c)` | $x_v=c$ |
| `dc.add_range(v, l, r)` | $l \le x_v \le r$ |

各制約を $x_{\mathrm{to}}-x_{\mathrm{from}} \le \mathrm{weight}$ の形の辺に変換し、追加した辺の番号（0-indexed）を返します。等式と範囲の制約では、追加した $2$ 辺の番号を `std::pair` で返します。

`dc.constraints()` は辺 `{from, to, weight}` の列を const 参照で、`dc.constraint_count()` は辺数 $M$ を返します。`dc.reserve(M)` で $M$ 辺分の領域をあらかじめ確保できます。

**制約**

- $0 \le u,v \le N$
- 符号反転や厳密不等号の変換後の重みが `long long` の範囲を超えると `std::overflow_error` を投げる

**計算量**

- 制約の追加は amortized $O(1)$ 時間
- `constraints()` と `constraint_count()` は $\Theta(1)$ 時間
- `reserve(M)` は現在の辺数を $M$ として $O(M)$ 時間

## solve()

```cpp
auto result = dc.solve();
```

全頂点の初期距離を $0$ として Bellman–Ford 法を実行します。結果は、その後 `dc(N)` に制約を追加しても変わりません。求めた解が `long long` の範囲を超えると `std::overflow_error` を投げます。

- `result.feasible()` は解が存在するかを返します。
- `result.negative_cycle()` は負閉路を構成する辺を巡回順に並べた列を const 参照で返します。解があるときは空列です。
- `result.values()` は解の一例 $(x_0,\ldots,x_{N-1})$ を const 参照で返します。各変数の値はその最大値とは限りません。
- `result.value(v)` はその解における $x_v$ を返します。原点を指定すると $0$ を返します。

**制約**

- `values()` と `value(v)` は `result.feasible()` が `true` のときのみ呼び出せる
- `value(v)` では $0 \le v \le N$

**計算量**

- `solve()` は $O(NM)$ 時間、$O(N+M)$ 空間
- `feasible()`、`negative_cycle()`、`values()`、`value(v)` は $\Theta(1)$ 時間

## 差の最大値・最小値

各上限・下限を `std::optional<long long>` で返します。求める上限または下限が存在しないときは `std::nullopt` を返します。有限の値が `long long` の範囲を超えると `std::overflow_error` を投げます。

- `result.max_difference(u, v)`、`result.min_difference(u, v)` は $x_v-x_u$ の最大値・最小値です。
- `result.upper_bound(v)`、`result.lower_bound(v)` は $x_v$ の最大値・最小値です。
- `result.upper_bounds(u)` は全変数について $x_v-x_u$ の最大値を並べた長さ $N$ の列です。引数を省略すると原点を使います。

解を用いて辺の重みを非負に変換し、呼び出しごとに Dijkstra 法を $1$ 回実行します。同じ始点からの上限を複数求める場合は `upper_bounds(u)` でまとめて取得できます。

**制約**

- `result.feasible()` が `true`
- $0 \le u,v \le N$

**計算量**

- $1$ 回の呼び出しにつき $O(N+M\log M)$ 時間、$O(N+M)$ 追加空間

## 使用例

```cpp
#include "src/graph/DifferenceConstraints.hpp"

int main() {
    DifferenceConstraints<> dc(3);
    dc.fix(0, 10);
    dc.add_range(0, 1, 2, 5);
    dc.add_lt(1, 2, 4);
    auto result = dc.solve();
    assert(result.feasible());
    assert(result.lower_bound(1) == 12 && result.upper_bound(1) == 15);
    assert(result.max_difference(0, 2) == 8);
    assert(!result.lower_bound(2));

    dc.add_lower_bound(2, 19);
    auto conflict = dc.solve();
    assert(!conflict.feasible() && !conflict.negative_cycle().empty());
}
```

## 参考

- [qandori/cp-library の DifferenceConstraints](https://qandori.github.io/cp-library/graph/difference_constraints.hpp.html) の API を参考にしています。
