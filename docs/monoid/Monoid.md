---
title: "Monoid"
documentation_of: //src/monoid/Monoid.hpp
---

`segtree<M>` などに渡す型 `M` の要件を C++ の concept で検査します。値の型と演算を一つの構造体にまとめると、異なるデータ構造で同じ定義を使えます。

モノイド型 `M` では、`M::S` 型の値を結合する `M::op(a, b)` と単位元を返す `M::e()` の $2$ 種類のオラクルを使います。遅延セグメント木では、`M::F` 型の作用を適用する `M::mapping(f, x)`、作用を合成する `M::composition(f, g)`、恒等作用を返す `M::id()` も使います。

これらのデータ構造の時間計算量は、各オラクルと値のコピーが定数時間で動くと仮定して示します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。例えば、長さ $N$ の列に対する `segtree<M>` の `prod(l, r)` は $O(f(n)\log N)$ 時間です。

## 用途別の一覧

以下はすべて `monoid` 名前空間にあり、値の型 `T` の既定値は `long long` です。

| 取得する値 | 更新 | 型 | ヘッダ |
| --- | --- | --- | --- |
| 和 | 一点代入 | `Sum<T>` | [Sum.hpp](./Sum.hpp.html) |
| 最小値 | 一点代入 | `Min<T>` | [Min.hpp](./Min.hpp.html) |
| 最大値 | 一点代入 | `Max<T>` | [Max.hpp](./Max.hpp.html) |
| 最大公約数 | 一点代入 | `Gcd<T>` | [Gcd.hpp](./Gcd.hpp.html) |
| XOR | 一点代入 | `Xor<T>` | [Xor.hpp](./Xor.hpp.html) |
| 和 | 区間加算・代入・アフィン変換 | `RangeAddSum<T>`、`RangeSetSum<T>`、`RangeAffineSum<T>` | [RangeSum.hpp](./RangeSum.hpp.html) |
| 最小値と最大値 | 区間加算・代入 | `RangeAddMinMax<T>`、`RangeSetMinMax<T>` | [RangeMinMax.hpp](./RangeMinMax.hpp.html) |
| 最小値と最大値 | 区間 chmin・chmax・上下限制約 | `RangeChmin<T>`、`RangeChmax<T>`、`RangeClamp<T>` | [RangeMinMax.hpp](./RangeMinMax.hpp.html) |

区間加算で最小値とその出現回数を求める場合は [MinCount](./MinCount.hpp.html) を使えます。

文字列の連結には [RollingHashMonoid](../string/RollingHashMonoid.hpp.html) を使えます。`segtree<RollingHashMonoid>` の区間積は、左から順に連結した文字列のハッシュ値と長さを保持します。

## monoid::Monoid

| 必要な型・式 | 要件 |
| --- | --- |
| `M::S` | コピー可能な区間積の型 |
| `M::op(a, b)` | `M::S` 型の `a` と `b` をこの順に結合し、`M::S` を返す |
| `M::e()` | 単位元を `M::S` で返す |

`segtree`、`dynamic_segtree`、`persistent_segtree`、`DisjointSparseTable`、`SqrtTree`、`PathMonoidProduct`、`SubtreeProduct`、`Doubling` がこの制約を使います。結合則と左右の単位元の性質は利用側で保証してください。可換性は不要です。

## monoid::LazyMonoid

`lazy_segtree` と `persistent_lazy_segtree` では、上記に加えて次の定義が必要です。

| 必要な型・式 | 要件 |
| --- | --- |
| `M::F` | コピー可能な作用の型 |
| `M::mapping(f, x)` | `M::F` 型の作用 `f` を `M::S` 型の値 `x` に適用し、`M::S` を返す |
| `M::composition(f, g)` | 先に `g`、次に `f` を適用する合成を `M::F` で返す |
| `M::id()` | 恒等写像を `M::F` で返す |

各演算は静的に呼び出せるように定義します。引数は値渡しと const 参照の両方を使えます。戻り値の型は完全一致が必要です。作用が区間積を保つこと、合成順、恒等写像の性質はコンパイル時の検査対象外です。

## monoid::BeatsMonoid

[`segtree_beats<M>`](../segment-tree/SegmentTreeBeats.hpp.html) では、`LazyMonoid` の型・式に加えて、`M::S` が公開された非 static メンバ `bool fail` を持つことを検査します。`M::mapping(f, x)` が区間積だけでは更新結果を求められないときに限り、`fail = true` を返します。葉で必ず成功することは利用側で保証してください。

## 使用例

```cpp
#include "src/monoid/Monoid.hpp"
#include "src/monoid/MinCount.hpp"
#include "src/segment-tree/SegmentTree.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

using M = MinCount<long long>;
static_assert(monoid::Monoid<M>);
static_assert(monoid::LazyMonoid<M>);

int main() {
    std::vector<M::S> a{ {2}, {1}, {3}};
    segtree<M> seg(a);
    lazy_segtree<M> lazy(a);
    lazy.apply(0, 1, -1);
    assert(seg.all_prod().count == 1);
    assert(lazy.all_prod().count == 2);
}
```
