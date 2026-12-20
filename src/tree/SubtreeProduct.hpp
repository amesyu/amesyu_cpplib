#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "EulerTour.hpp"
#include "../segment-tree/SegmentTree.hpp"

/**
 * @brief SubtreeProduct
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/SubtreeProduct.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
template <monoid::Monoid M> struct SubtreeProduct {
    using S = typename M::S;

    template <class G>
    SubtreeProduct(const G& g, const std::vector<S>& a, int root = 0) : tour(g, root) {
        assert(a.size() == tour.order.size());
        std::vector<S> v;
        for (int u : tour.order) v.push_back(a[u]);
        seg = segtree<M>(v);
    }

    void set(int v, S x) { seg.set(tour.in.at(v), x); }

    S get(int v) const { return seg.get(tour.in.at(v)); }

    S prod(int v) const {
        auto [l, r] = tour.idx(v);
        return seg.prod(l, r);
    }

  private:
    EulerTour tour;
    segtree<M> seg;
};
