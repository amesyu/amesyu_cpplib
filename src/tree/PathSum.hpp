#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "EulerTour.hpp"
#include "LowestCommonAncestor.hpp"
#include "../fenwick-tree/FenwickTree.hpp"

/**
 * @brief 木の頂点和 (Euler Tour + Fenwick Tree, 更新・パス和 O(log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/PathSum.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T = long long> struct PathSum {
    PathSum(const Tree& g, const std::vector<T>& a, int root = 0)
        : tour(g, root), lca(g, root), bit(g.size() + 1), values(g.size()) {
        assert(int(a.size()) == g.size());
        for (int v = 0; v < g.size(); ++v) add(v, a[v]);
    }

    void add(int v, T x) {
        auto [l, r] = tour.idx(v);
        values[v] += x;
        bit.add(l, x);
        bit.add(r, -x);
    }

    T get(int v) const { return values.at(v); }

    void set(int v, T x) { add(v, x - get(v)); }

    T root_sum(int v) const { return bit.get(tour.in.at(v) + 1); }

    T sum(int u, int v) const {
        int w = lca.get(u, v);
        return (root_sum(u) - root_sum(w)) + (root_sum(v) - root_sum(w)) + get(w);
    }

  private:
    EulerTour tour;
    LowestCommonAncestor lca;
    FenwickTree<T> bit;
    std::vector<T> values;
};
