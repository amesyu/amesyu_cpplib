---
title: "SegmentTreeBeats"
documentation_of: //src/segment-tree/SegmentTreeBeats.hpp
---

`segtree_beats<M>` は、区間積の情報だけでは更新結果を求められない場合に、子に作用を伝播して区間積を再計算します。[抽象化 Segment Tree Beats の実装方法](https://rsm9.hatenablog.com/entry/2021/02/01/220408#実装方法) に沿った実装です。

コンストラクタと `set`、`get`、`apply`、`prod`、`all_prod`、`max_right`、`min_left` の使い方は [LazySegmentTree](./LazySegmentTree.hpp.html) と同じです。`SegmentTreeBeats<M>` という別名も使えます。

## モノイドの要件

[`monoid::BeatsMonoid`](../monoid/Monoid.hpp.html) が `LazyMonoid` の型・式と、`M::S` の公開メンバ `bool fail` をコンパイル時に検査します。

- 初期値、`set` に渡す値、`e()`、`op` の結果では `fail = false` とします。
- `mapping(f, x)` は更新後の区間積を求められないときだけ `fail = true` を返します。葉では必ず成功させてください。
- `composition(f, g)` は $g$ の後に $f$ を適用します。`mapping` が失敗したときも、保留中の作用と合成してから両方の子に伝播します。

## 計算量

長さを $N$、モノイドの演算と探索の判定を定数時間とします。構築には $\Theta(N)$ 時間と $\Theta(N)$ 空間を使います。

1 回の操作中に `mapping` が $K$ 回失敗すると、その操作は $O(\log N+K)$ 時間です。失敗 1 回につき子 2 つへの作用と親の再計算が増えます。`all_prod()` は $\Theta(1)$ 時間です。償却計算量はモノイドごとに失敗回数の合計を評価してください。

## 使用例

区間 chmin と区間和の例です。初期値と chmin の上限は非負で、総和は `long long` に収まるものとします。

`second` は最大値を除いた残りの値の最大値です。該当する値がなければ $-1$ とします。`second < f < mx` なら最大値の個数だけで和を更新できます。`f <= second` なら `fail` を立てます。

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
    seg.apply(0, 4, 7);  // 最大値だけを更新
    seg.apply(0, 4, 5);  // 根で失敗し、子から再計算
    assert(seg.all_prod().sum == 13);
    assert(seg.prod(1, 3).sum == 6);
}
```
