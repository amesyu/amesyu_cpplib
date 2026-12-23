#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/CompressHelper.hpp"
#include "SegmentTree.hpp"

/**
 * @brief CompressedSegmentTree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/CompressedSegmentTree.hpp
 * @date 2026-12-23 18:15 (JST)
 * @commit e5eadce
 */
// 更新する座標を add_key で全て登録し, build してから使う. 未登録の座標の値は e().
template <monoid::Monoid M, class Key = long long>
struct compressed_segtree {
    using S = typename M::S;

    void add_key(Key p) {
        assert(!built);
        keys.xs.push_back(std::move(p));
    }

    void build() {
        assert(!built);
        built = true;
        keys = CompressHelper<Key>(std::move(keys.xs));
        seg = segtree<M>(keys.size());
    }

    int key_count() const {
        assert(built);
        return keys.size();
    }

    void set(const Key& p, S x) {
        int i = index(p);
        assert(i < keys.size() && keys.xs[i] == p);
        seg.set(i, std::move(x));
    }

    S get(const Key& p) const {
        int i = index(p);
        return i < keys.size() && keys.xs[i] == p ? seg.get(i) : M::e();
    }

    S prod(const Key& l, const Key& r) const {
        assert(!(r < l));
        return seg.prod(index(l), index(r));
    }

    S all_prod() const {
        assert(built);
        return seg.all_prod();
    }

  private:
    bool built = false;
    CompressHelper<Key> keys;
    segtree<M> seg;

    int index(const Key& p) const {
        assert(built);
        return keys.get(p);
    }
};

template <monoid::Monoid M, class Key = long long>
using CompressedSegmentTree = compressed_segtree<M, Key>;
