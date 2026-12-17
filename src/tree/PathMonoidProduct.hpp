#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "HeavyLightDecomposition.hpp"
#include "../segment-tree/SegmentTree.hpp"

/**
 * @brief パス上のモノイド積 (HLD + セグメント木, 非可換対応, O(log² n))
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class S, S (*op)(S, S), S (*e)(), class G = Graph> struct PathMonoidProduct {
    // HLD が隣接リストの順序を変更する.
    PathMonoidProduct(G& g, const std::vector<S>& a, int root = 0) : hld(g, root) {
        assert(int(a.size()) == int(g.size()));
        std::vector<Product> v(a.size(), identity());
        for (int i = 0; i < int(a.size()); ++i) v[hld.down[i]] = {a[i], a[i]};
        seg = decltype(seg)(v);
    }

    void set(int v, S x) { seg.set(hld.down.at(v), {x, x}); }

    S get(int v) const { return seg.get(hld.down.at(v)).forward; }

    // vertex=false なら辺の値を子の位置に置き, LCA を除く.
    S prod(int u, int v, bool vertex = true) {
        S res = e();
        hld.path_noncommutative_query(u, v, vertex, [&](int l, int r) {
            res = op(res, l < r ? seg.prod(l, r).forward : seg.prod(r, l).backward);
        });
        return res;
    }

  private:
    struct Product {
        S forward, backward;
    };

    static Product merge(Product a, Product b) {
        return {op(a.forward, b.forward), op(b.backward, a.backward)};
    }

    static Product identity() { return {e(), e()}; }

    HeavyLightDecomposition<G> hld;
    segtree<Product, merge, identity> seg;
};
