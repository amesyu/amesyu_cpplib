---
title: "SegmentTreeBeats"
documentation_of: //src/segment-tree/SegmentTreeBeats.hpp
---

`segtree_beats<M>` は、区間積の情報だけでは更新結果を求められない場合に、子に作用を伝播して区間積を再計算します。[抽象化 Segment Tree Beats の実装方法](https://rsm9.hatenablog.com/entry/2021/02/01/220408#実装方法) に沿った実装です。

コンストラクタと `set(p, x)`、`get(p)`、`apply(p, f)`、`apply(l, r, f)`、`prod(l, r)`、`all_prod()`、`max_right(l, g)`、`min_left(r, g)` の使い方は [LazySegmentTree](./LazySegmentTree.hpp.html) と同じです。`SegmentTreeBeats<M>` という別名も使えます。

## モノイドの要件

モノイド型 `M` に、値の型 `M::S`、値を順に結合する `M::op(a, b)`、単位元を返す `M::e()` を定義します。さらに、作用の型 `M::F`、作用を値に適用する `M::mapping(f, x)`、`g` の後に `f` を適用する合成 `M::composition(f, g)`、恒等作用を返す `M::id()` を定義します。

[`monoid::BeatsMonoid`](../monoid/Monoid.hpp.html) が `LazyMonoid` の型・式と、`M::S` の公開メンバ `bool fail` をコンパイル時に検査します。

- 初期値、`set(p, x)` に渡す値、`M::e()`、`M::op(a, b)` の結果では `fail = false` とします。
- `M::mapping(f, x)` は更新後の区間積を求められないときだけ `fail = true` を返します。葉では必ず成功させてください。
- `M::composition(f, g)` は $g$ の後に $f$ を適用します。`M::mapping(f, x)` が失敗したときも、保留中の作用と合成してから両方の子に伝播します。

## 計算量

計算量は、これら $5$ 種類のオラクル、探索の判定 `g(x)`、値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

列の長さは $0 \le N \le 10^8$ とします。構築には $O(N)$ 時間と $\Theta(N)$ 空間を使います。

$1$ 回の操作中に `M::mapping(f, x)` が $K$ 回失敗すると、その操作は $O(\log N+K)$ 時間です。失敗 $1$ 回につき子 $2$ つへの作用と親の再計算が増えます。`all_prod()` は $O(1)$ 時間です。amortized の評価には、モノイドごとに失敗回数の合計を見積もる必要があります。

## 使用例

```cpp
#include "src/segment-tree/SegmentTreeBeats.hpp"

struct ChminSum {
    struct S {
        long long sum, mx = sum, second = -1;
        int count = 1;
        bool fail = false;
    };
    using F = long long;

    static S e() { return {0, -1, -1, 0}; }
    static S op(S a, S b) {
        if (a.mx < b.mx) std::swap(a, b);
        a.sum += b.sum;
        if (a.mx == b.mx) {
            a.count += b.count;
            a.second = std::max(a.second, b.second);
        } else {
            a.second = std::max(a.second, b.mx);
        }
        return a;
    }
    static F id() { return LLONG_MAX; }
    static F composition(F f, F g) { return std::min(f, g); }
    static S mapping(F f, S x) {
        if (x.mx <= f) return x;
        if (f <= x.second) {
            x.fail = true;
            return x;
        }
        x.sum -= (x.mx - f) * x.count;
        x.mx = f;
        return x;
    }
};

int main() {
    std::vector<ChminSum::S> a{ {8}, {1}, {6}, {2}};
    segtree_beats<ChminSum> seg(a);
    seg.apply(0, 4, 7);  // 7, 1, 6, 2
    seg.apply(0, 4, 5);  // 5, 1, 5, 2
    assert(seg.all_prod().sum == 13);
    assert(seg.prod(1, 3).sum == 6);
}
```

非負整数列の各要素に区間 chmin を適用し、区間和を求めます。
