#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief 永続セグメント木 (一点更新・区間積, set は新しい版を返す)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/PersistentSegmentTree.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <monoid::Monoid M>
struct persistent_segtree {
    using S = typename M::S;

    explicit persistent_segtree(int n = 0) : n(n) { assert(n >= 0); }

    explicit persistent_segtree(const std::vector<S>& a) : n(a.size()), root(build(a, 0, n)) {}

    S all_prod() const { return value(root); }

    S get(int p) const { return prod(p, p + 1); }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query(root, 0, n, l, r);
    }

    persistent_segtree set(int p, S x) const {
        assert(0 <= p && p < n);
        auto res = *this;
        res.root = update(root, 0, n, p, x);
        return res;
    }

  private:
    struct Node;
    using Ptr = std::shared_ptr<const Node>;

    struct Node {
        S data;
        Ptr left, right;
    };

    int n;
    Ptr root;

    static S value(const Ptr& v) { return v ? v->data : M::e(); }

    static Ptr merge(Ptr l, Ptr r) {
        return std::make_shared<Node>(Node{M::op(value(l), value(r)), l, r});
    }

    static Ptr build(const std::vector<S>& a, int l, int r) {
        if (l == r) return {};
        if (l + 1 == r) return std::make_shared<Node>(Node{a[l], {}, {}});
        int m = std::midpoint(l, r);
        return merge(build(a, l, m), build(a, m, r));
    }

    static Ptr update(const Ptr& v, int l, int r, int p, const S& x) {
        if (l + 1 == r) return std::make_shared<Node>(Node{x, {}, {}});
        int m = std::midpoint(l, r);
        Ptr a = v ? v->left : nullptr, b = v ? v->right : nullptr;
        if (p < m)
            a = update(a, l, m, p, x);
        else
            b = update(b, m, r, p, x);
        return merge(a, b);
    }

    static S query(const Ptr& v, int l, int r, int a, int b) {
        if (!v || b <= l || r <= a) return M::e();
        if (a <= l && r <= b) return v->data;
        int m = std::midpoint(l, r);
        return M::op(query(v->left, l, m, a, b), query(v->right, m, r, a, b));
    }
};

template <monoid::Monoid M>
using PersistentSegmentTree = persistent_segtree<M>;
