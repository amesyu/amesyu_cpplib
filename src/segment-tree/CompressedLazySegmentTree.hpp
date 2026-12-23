#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/CompressHelper.hpp"
#include "LazySegmentTree.hpp"

/**
 * @brief CompressedLazySegmentTree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/CompressedLazySegmentTree.hpp
 * @date 2026-12-23 18:15 (JST)
 * @commit e5eadce
 */
// 更新・取得する区間を add_range (一点なら add_key) で全て登録し, build してから使う.
// 隣り合う境界の間 [a, b) の積を 1 つの葉で持つ.
template <monoid::LazyMonoid M, std::integral Key = long long>
struct compressed_lazy_segtree {
    using S = typename M::S;
    using F = typename M::F;

    void add_range(Key l, Key r) {
        assert(!built && l <= r);
        if (l == r) return;
        bounds.xs.push_back(l);
        bounds.xs.push_back(r);
    }

    void add_key(Key p) {
        assert(p < std::numeric_limits<Key>::max());
        add_range(p, p + 1);
    }

    // init(a, b) : 座標 [a, b) の初期値の積
    template <class Init>
        requires std::is_invocable_r_v<S, Init&, Key, Key>
    void build(Init init) {
        assert(!built);
        built = true;
        bounds = CompressHelper<Key>(std::move(bounds.xs));
        std::vector<S> leaves;
        leaves.reserve(bounds.size());
        for (int i = 0; i + 1 < bounds.size(); ++i)
            leaves.push_back(init(bounds.xs[i], bounds.xs[i + 1]));
        seg = lazy_segtree<M>(leaves);
    }

    int leaf_count() const {
        assert(built);
        return std::max(0, bounds.size() - 1);
    }

    void set(Key p, S x) { seg.set(point(p), std::move(x)); }

    S get(Key p) { return seg.get(point(p)); }

    void apply(Key p, F f) { seg.apply(point(p), std::move(f)); }

    void apply(Key l, Key r, F f) {
        assert(built && l <= r);
        if (l < r) seg.apply(index(l), index(r), std::move(f));
    }

    S prod(Key l, Key r) {
        assert(built && l <= r);
        return l == r ? M::e() : seg.prod(index(l), index(r));
    }

    // 登録した最小の境界から最大の境界までの積
    S all_prod() const {
        assert(built);
        return seg.all_prod();
    }

  private:
    bool built = false;
    CompressHelper<Key> bounds;
    lazy_segtree<M> seg;

    int index(Key p) const {
        assert(built);
        int i = bounds.get(p);
        assert(i < bounds.size() && bounds.xs[i] == p);
        return i;
    }

    // [p, p + 1) だけを表す葉
    int point(Key p) const {
        int i = index(p);
        assert(i + 1 < bounds.size() && bounds.xs[i + 1] - 1 == p);
        return i;
    }
};

template <monoid::LazyMonoid M, std::integral Key = long long>
using CompressedLazySegmentTree = compressed_lazy_segtree<M, Key>;
