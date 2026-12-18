#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "HeavyLightDecomposition.hpp"
#include "../segment-tree/SegmentTree.hpp"

/**
 * @brief パス上のモノイド積 (HLD + セグメント木, 非可換対応, O(log² n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/PathMonoidProduct.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <monoid::Monoid M, class G = Graph> struct PathMonoidProduct {
    using S = typename M::S;

    // HLD が隣接リストの順序を変更する.
    PathMonoidProduct(G& g, const std::vector<S>& a, int root = 0) : hld(g, root) {
        assert(int(a.size()) == int(g.size()));
        std::vector<typename Bidirectional::S> v(a.size(), Bidirectional::e());
        for (int i = 0; i < int(a.size()); ++i) v[hld.down[i]] = {a[i], a[i]};
        seg = decltype(seg)(v);
    }

    void set(int v, S x) { seg.set(hld.down.at(v), {x, x}); }

    S get(int v) const { return seg.get(hld.down.at(v)).forward; }

    // vertex=false なら辺の値を子の位置に置き, LCA を除く.
    S prod(int u, int v, bool vertex = true) {
        S res = M::e();
        hld.path_noncommutative_query(u, v, vertex, [&](int l, int r) {
            res = M::op(res, l < r ? seg.prod(l, r).forward : seg.prod(r, l).backward);
        });
        return res;
    }

  private:
    struct Bidirectional {
        struct S {
            typename M::S forward, backward;
        };

        static S op(const S& a, const S& b) {
            return {M::op(a.forward, b.forward), M::op(b.backward, a.backward)};
        }

        static S e() { return {M::e(), M::e()}; }
    };

    HeavyLightDecomposition<G> hld;
    segtree<Bidirectional> seg;
};
