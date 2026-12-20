---
title: "PRandR"
documentation_of: //src/graph/PRandR.hpp
---

`pruned_report_and_run(g, inf)` は `WeightedGraph<T>` の全点対最短距離を `std::vector<std::vector<T>>` で返します。頂点数を N、辺数を M とすると、時間計算量は O(N(N + M))、空間計算量は O(N² + M) です。

| 始点 s と終点 t の関係 | 戻り値の `[s][t]` |
| --- | --- |
| s から t へ到達できない | `inf` |
| s から負閉路へ到達でき、その負閉路から t へ到達できる | `-inf` |
| それ以外 | s から t への最短距離 |

`T` には符号付き整数型または浮動小数点型を使います。`inf` の既定値は整数型で `std::numeric_limits<T>::max()`、浮動小数点型で正の無限大です。有限の最短距離がすべて `-inf` より大きく `inf` より小さくなるように型と値を選んでください。浮動小数点型では丸め誤差が経路の比較や負閉路の判定に影響することがあります。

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

## アルゴリズム

負辺がある場合は、強連結成分をトポロジカル順に処理します。各成分内で Bellman–Ford 法を実行し、負閉路のある成分を除きながら Johnson 法のポテンシャルを求めます。負閉路が見つかった場合は、最後に元のグラフで各始点から負閉路を経由して到達できる頂点を調べます。

Pruned Report-and-Run (PR&R) では、各始点から近い順に頂点を 1 つずつ確定します。隣接頂点が確定した頂点の列を使って次の候補を選び、候補が改善されたときは、確定した最短経路の先頭の辺と候補の末尾の辺を使って通知先を絞ります。

## 参考

- [著者による Pruned Report-and-Run の解説](https://qiita.com/vi_24E/items/8ced65da693053d0b298)
- [Kawarabayashi, Kohara, Masuda, Pruned Report-and-Run](https://arxiv.org/abs/2612.10885)
