---
title: "OfflineDynamicConnectivity"
documentation_of: //src/graph/OfflineDynamicConnectivity.hpp
---

無向グラフの辺の追加・削除、連結判定、連結成分ごとの頂点和の計算をオフラインで行います。

## コンストラクタ

```cpp
OfflineDynamicConnectivity g(int N)
OfflineDynamicConnectivity g(std::vector<long long> a)
```

頂点数 $N$、辺数 $0$ の無向グラフを作ります。各頂点の値を第 $1$ 形式では $0$ で、第 $2$ 形式では長さ $N$ の配列 `a` で初期化します。

**制約**

- $0 \le N \le 10^8$

**計算量**

- 第 $1$ 形式は時間・空間ともに $\Theta(1)$
- 第 $2$ 形式は $\Theta(N)$ 時間、$\Theta(N)$ 空間。配列をムーブする場合は $\Theta(1)$ 時間

## link(u, v), cut(u, v)

```cpp
void g.link(int u, int v)
void g.cut(int u, int v)
```

`link(u, v)` は辺 $(u,v)$ を $1$ 本追加し、`cut(u, v)` は辺 $(u,v)$ を $1$ 本削除します。自己ループの追加と存在しない辺の削除は無視します。

**制約**

- $0 \le u,v < N$
- 多重辺を許す

**計算量**

- amortized expected $O(1)$ 時間

## add(v, delta)

```cpp
void g.add(int v, long long delta)
```

頂点 $v$ の値に $\mathrm{delta}$ を加えます。

**制約**

- $0 \le v < N$

**計算量**

- amortized $\Theta(1)$ 時間

## same(u, v), size(v), components(), component_sum(v)

```cpp
int g.same(int u, int v)
int g.size(int v)
int g.components()
int g.component_sum(int v)
```

クエリを登録し、0-indexed のクエリ番号を返します。

`same(u, v)` の答えは $u,v$ が同じ連結成分に属するなら $1$、そうでなければ $0$ です。`size(v)` と `component_sum(v)` は $v$ の属する連結成分の頂点数と頂点和をそれぞれ求めます。`components()` は連結成分の個数を求めます。

**制約**

- $0 \le u,v < N$

**計算量**

- amortized $\Theta(1)$ 時間

## run()

```cpp
std::vector<long long> g.run() const
```

各クエリの登録時点での答えを登録順に返します。操作を追加して再度呼び出すと、すべてのクエリの答えを再計算します。

辺が存在する期間をセグメント木の区間に分け、併合を取り消せる UnionFind で連結成分を管理します。

**制約**

- 更新とクエリの合計を $Q$ として $0 \le Q \le 5\times 10^6$
- セグメント木に格納する辺の延べ本数が `int` に収まる
- 頂点の値と計算途中の和が `long long` に収まる

**計算量**

- $O(N+Q\log Q\log N)$ 時間
- $O(N+Q\log Q)$ 空間

## 使用例

```cpp
#include "src/graph/OfflineDynamicConnectivity.hpp"

int main() {
    OfflineDynamicConnectivity g({1, 2, 4});
    g.link(0, 1);
    g.link(1, 2);
    int a = g.same(0, 2);
    g.add(1, 10);
    g.cut(1, 2);
    int b = g.same(0, 2);
    int c = g.component_sum(0);
    auto ans = g.run();
    assert(ans[a] == 1 && ans[b] == 0);
    assert(ans[c] == 13);
}
```
