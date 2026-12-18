---
title: "木の距離頻度表 (最長パス分解と畳み込み, O(n log n))"
documentation_of: //src/tree/FrequencyTableOfTreeDistance.hpp
---

無向木の各距離 d について、距離が d の異なる 2 頂点の組数を `ans[d]` に格納します。順序は区別せず、`ans[0]` は 0 です。空の木には空の配列を返します。計算量は時間 O(n log n)、空間 O(n) です。

## 数え方

1. 頂点 0 を根にして、各頂点から最も深い葉につながる子を選び、木をパスに分けます。下のパスから順に、パスの先頭からの距離分布を計算します。
2. パスの位置 i に付く枝の深さ t を、パスの両端から測った 2 種類の距離分布に足します。これらを畳み込んでパスの辺数だけ添字を戻すと、異なる位置 i, j の点対は正しい距離 `t + u + abs(i - j)` と余分な距離 `t + u - abs(i - j)` に寄与します。
3. 枝の高さの昇順に処理し、Fenwick 木で位置の左右を区別して余分な正の距離だけを引きます。同じ位置での重複と、同じ子の部分木で集計済みの対も引きます。

各パスの長さの総和は n です。各位置の枝の最大の高さも、そこから始まる子のパスの長さで抑えられるため、総和は O(n) です。このため畳み込みの入力長の総和と Fenwick 木への操作回数はともに O(n) です。

[手法の解説 (toomer)](https://codeforces.com/blog/entry/157677) も参照してください。内部の [畳み込み](../convolution/Convolution.hpp.html) では NTT の変換長が 2^25 以下である必要があります。

## 使用例

```cpp
#include "src/tree/FrequencyTableOfTreeDistance.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    auto freq = frequency_table_of_tree_distance(g);
    assert(freq[1] == 3 && freq[2] == 3);
}
```
