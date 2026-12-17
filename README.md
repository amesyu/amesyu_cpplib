# amesyu_cpplib

[![Actions Status](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml/badge.svg)](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml)
[![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=+&color=brightgreen&logo=github)](https://amesyu.github.io/amesyu_cpplib/)
[![amesyu](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fatcoder%2Fjson%2Famesyu)](https://atcoder.jp/users/amesyu)

競技プログラミング用 C++ ライブラリ

## 構成

- `src/<category>/*.hpp` : ライブラリ本体 (各ファイルは `#include <bits/stdc++.h>` 込みで単体で include 可能)
- `verify/<category>/*.test.cpp` : [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper) による verify
- [TODO.md](TODO.md) : 実装予定と進捗
- [HISTORY.md](HISTORY.md) : 各機能の最終更新日時と commit 履歴 (CI が自動生成)

各ファイルの `@brief` の下の `@date` / `@commit` は CI が自動で書き込みます.

## 使い方

GCC の C++23 で使用します. 必要なヘッダを `src` 以下から include してください.
添字は 0 始まりで, 区間クエリは半開区間 `[l, r)` です.
永続データ構造の `set` / `apply` は更新後の版を返します.
幾何の型と関数は `geometry` 名前空間にあります.

### 長方形の和集合の面積

```cpp
#include "src/data-structure/AreaOfUnionOfRectangles.hpp"

int main() {
    AreaOfUnionOfRectangles<long long> rects;
    rects.add(0, 0, 2, 2);  // 左, 下, 右, 上
    rects.add(1, 1, 3, 3);
    std::cout << rects.run() << '\n';  // 7
}
```

`run()` は長方形の数を n として時間 O(n log n), 空間 O(n) です.
座標差と面積が収まる型を指定してください.
圧縮した各区間の長さを重みにして, 被覆数の最小値が 0 のときだけその重みを全長から引きます.

### 区間加算と最小値の個数

[`MinCount<T, Count>`](src/monoid/MinCount.hpp) の要素は `{最小値, 重み}` です.
重みの既定値は 1 で, 同じ最小値を持つ要素の重みを合計します.

```cpp
#include "src/monoid/MinCount.hpp"
#include "src/segment-tree/LazySegmentTree.hpp"

int main() {
    using M = MinCount<long long>;
    std::vector<M::S> a{{3}, {1}, {2}};
    lazy_segtree<M::S, M::op, M::e, M::F, M::mapping, M::composition, M::id> seg(a);
    seg.apply(2, 3, -1);
    auto [mn, count] = seg.all_prod();  // mn = 1, count = 2
}
```

### 重み付き Union Find

[`WeightedUnionFind<T>`](src/data-structure/WeightedUnionFind.hpp) は
`diff(x, y) = potential(y) - potential(x)` を管理します.
`merge(x, y, w)` は差を w に制約し, 成功時に代表元, 矛盾時に `-1` を返します.
`unite` は新しく連結した場合のみ `true` です. `diff` は連結な頂点間で使用してください.
群の演算・単位元・逆元を指定する例は [テスト](verify/data-structure/weighted_union_find.test.cpp) にあります.

### Binary Trie

[`BinaryTrie<T, Bits>`](src/segment-tree/BinaryTrie.hpp) は非負整数の多重集合です.
`insert(x, n)` と `erase(x, n)` は n 個ずつ操作します (既定値 1).
`xor_all(x)` は全要素を O(1) で更新します.
`kth_smallest(k, bias)` は各値と bias の XOR を昇順に並べたときの k 番目の値を O(Bits) で返します.
`lower_bound` と `upper_bound` も同じ順序での挿入位置を返します.

### 動的セグメント木

[`dynamic_segtree<S, op, e>`](src/segment-tree/DynamicSegmentTree.hpp) は
区間 `[0, n)` または `[l, r)` を指定して構築します. 既定の座標型は `long long` です.
AVL 木に更新済みの座標のみを保持し, 未更新の座標は単位元として扱います.
更新した異なる座標数を N として, 空間 O(N), `set`・`get`・`prod`・`max_right`・`min_left` は
各 O(log N), `all_prod` は O(1) です.

```cpp
#include "src/data-structure/WeightedUnionFind.hpp"
#include "src/segment-tree/BinaryTrie.hpp"
#include "src/segment-tree/DynamicSegmentTree.hpp"

long long op(long long a, long long b) { return a + b; }
long long e() { return 0; }

int main() {
    WeightedUnionFind<> uf(3);
    uf.merge(0, 1, 5);
    uf.merge(1, 2, -2);
    assert(uf.diff(0, 2) == 3);

    BinaryTrie<unsigned, 30> trie;
    trie.insert(5, 2);
    trie.insert(2);
    assert(trie.min_xor(4) == 1);

    dynamic_segtree<long long, op, e> seg(1LL << 60);
    seg.set(3, 5);
    seg.set(1LL << 50, 8);
    assert(seg.prod(0, 1LL << 50) == 5);
    assert(seg.all_prod() == 13);
}
```

## ローカルで verify する

```sh
pip install 'setuptools<81' online-judge-verify-helper
ulimit -s unlimited
oj-verify run verify/tree/lca.test.cpp
```

## Credits

最大流・最小費用流・接尾辞配列には [AtCoder Library](https://github.com/atcoder/ac-library) (CC0 1.0) を一部改変して使用しています.

CI (verify / docs のワークフロー) は [lmorinn/library](https://github.com/lmorinn/library) の構成をもとにしています.
