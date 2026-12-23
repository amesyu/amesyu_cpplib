---
title: "FrequencyTableOfTreeDistance"
documentation_of: //src/typical/FrequencyTableOfTreeDistance.hpp
---

## frequency_table_of_tree_distance(g)

```cpp
std::vector<long long> frequency_table_of_tree_distance(const G& g)
```

無向木の各距離 $d$ について、距離が $d$ の異なる $2$ 頂点の組数を `ans[d]` に格納します。順序は区別せず、`ans[0]` は $0$ です。空の木には空の配列を返します。

**制約**

- $0 \le N \le \lfloor (2^{25}+2)/3 \rfloor$（木の形によらず利用できる範囲）
- $N$ 頂点の無向木または空グラフ
- $0 \le v < N$
- 各辺を両方向に $1$ 回ずつ登録する

**計算量**

- $O(N\log N)$ 時間
- $\Theta(N)$ 空間

## 使用例

```cpp
#include "src/typical/FrequencyTableOfTreeDistance.hpp"

int main() {
    Tree g(4);
    g.add_undirected_edge(0, 1);
    g.add_undirected_edge(1, 2);
    g.add_undirected_edge(1, 3);
    auto freq = frequency_table_of_tree_distance(g);
    assert(freq[1] == 3 && freq[2] == 3);
}
```

## 参考

- [toomer による Frequency Table of Tree Distance の解説](https://codeforces.com/blog/entry/157677)
- [Convolution](../convolution/Convolution.hpp.html)
