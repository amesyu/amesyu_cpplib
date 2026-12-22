---
title: "PRandR"
documentation_of: //src/graph/PRandR.hpp
---

## pruned_report_and_run

```cpp
std::vector<std::vector<T>> pruned_report_and_run(const WeightedGraph<T>& g)
std::vector<std::vector<T>> pruned_report_and_run(const WeightedGraph<T>& g, T inf)
```

`WeightedGraph<T>` の全点対最短距離を `std::vector<std::vector<T>>` で返します。頂点数を $N$、辺数を $M$ とします。

| 始点 $s$ と終点 $t$ の関係 | 戻り値の `[s][t]` |
| --- | --- |
| $s$ から $t$ へ到達できない | `inf` |
| $s$ から負閉路へ到達でき、その負閉路から $t$ へ到達できる | `-inf` |
| それ以外 | $s$ から $t$ への最短距離 |

`inf` の既定値は整数型で `std::numeric_limits<T>::max()`、浮動小数点型で正の無限大です。浮動小数点型では丸め誤差が経路の比較や負閉路の判定に影響することがあります。

**制約**

- 頂点数は $0 \le N$
- 辺の両端は $0 \le u,v < N$
- `T` は符号付き整数型または浮動小数点型
- 辺の重みは有限
- 負辺・負閉路・多重辺・自己ループを許す
- $0 < \mathrm{inf}$
- すべての有限な最短距離 $d$ が $-\mathrm{inf} < d < \mathrm{inf}$ を満たす

**計算量**

- $\Theta(N(N+M))$ 時間
- $\Theta(N^2+M)$ 空間

整数の辺重みを使い、`Path` が 32 バイト、`int` が 4 バイトの環境では、経路の表と 2 つの索引表だけで約 $40N^2$ バイト (例: $N=3000$ で約 360 MB) を使います。このほかに確定順や候補の保存領域が必要です。距離の表を作る前に、索引表と候補の保存領域を解放します。

## 使用例

```cpp
#include "src/graph/PRandR.hpp"

int main() {
    WeightedGraph<long long> g(5);
    g.add_directed_edge(0, 1, 2);
    g.add_directed_edge(1, 2, -3);
    g.add_directed_edge(2, 1, 1);
    g.add_directed_edge(2, 3, 4);
    g.add_directed_edge(0, 4, -1);

    constexpr long long inf = 1LL << 60;
    auto d = pruned_report_and_run(g, inf);
    assert(d[0][3] == -inf); // 1 と 2 の間を何度でも回れる
    assert(d[0][4] == -1);   // 負閉路から 4 には進めない
    assert(d[3][0] == inf);
    assert(d[0][0] == 0);
}
```

## 参考

- [著者による Pruned Report-and-Run の解説](https://qiita.com/vi_24E/items/8ced65da693053d0b298)
- [Kawarabayashi, Kohara, Masuda, Pruned Report-and-Run](https://arxiv.org/abs/2612.10885)
