#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief 永続遅延セグメント木 (set / apply は新しい版を返す)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/PersistentLazySegmentTree.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <monoid::LazyMonoid M>
struct persistent_lazy_segtree {
    using S = typename M::S;
    using F = typename M::F;

    explicit persistent_lazy_segtree(int n = 0) : persistent_lazy_segtree(std::vector<S>(n, M::e())) {}

    explicit persistent_lazy_segtree(const std::vector<S>& a) : n(a.size()), root(build(a, 0, n)) {}

    S all_prod() const { return root ? root->value : M::e(); }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query(root, 0, n, l, r, M::id());
    }

    S get(int p) const { return prod(p, p + 1); }

    persistent_lazy_segtree set(int p, S x) const {
        assert(0 <= p && p < n);
        auto res = *this;
        res.root = update(root, 0, n, p, p + 1, M::id(), M::id(), &x);
        return res;
    }

    persistent_lazy_segtree apply(int p, F f) const { return apply(p, p + 1, f); }

    persistent_lazy_segtree apply(int l, int r, F f) const {
        assert(0 <= l && l <= r && r <= n);
        auto res = *this;
        if (l < r) res.root = update(root, 0, n, l, r, M::id(), f, nullptr);
        return res;
    }

  private:
    struct Node;
    using Ptr = std::shared_ptr<const Node>;

    struct Node {
        S value;
        F lazy;
        Ptr left, right;
    };

    int n;
    Ptr root;

    static Ptr merge(Ptr left, Ptr right) {
        return std::make_shared<Node>(Node{M::op(left->value, right->value), M::id(), left, right});
    }

    static Ptr build(const std::vector<S>& a, int l, int r) {
        if (l == r) return {};
        if (l + 1 == r) return std::make_shared<Node>(Node{a[l], M::id(), {}, {}});
        int m = (l + r) / 2;
        return merge(build(a, l, m), build(a, m, r));
    }

    // 祖先の未伝播の作用は引数で渡し, 既存のノードには書き込まない.
    static S query(const Ptr& v, int l, int r, int a, int b, F carry) {
        if (b <= l || r <= a) return M::e();
        if (a <= l && r <= b) return M::mapping(carry, v->value);
        int m = (l + r) / 2;
        carry = M::composition(carry, v->lazy);
        return M::op(query(v->left, l, m, a, b, carry), query(v->right, m, r, a, b, carry));
    }

    static Ptr update(const Ptr& v, int l, int r, int a, int b, F carry, F f, const S* x) {
        if (b <= l || r <= a || (a <= l && r <= b)) {
            if (a <= l && r <= b) {
                if (x) return std::make_shared<Node>(Node{*x, M::id(), {}, {}});
                carry = M::composition(f, carry);
            }
            return std::make_shared<Node>(
                Node{M::mapping(carry, v->value), M::composition(carry, v->lazy), v->left, v->right});
        }
        int m = (l + r) / 2;
        carry = M::composition(carry, v->lazy);
        return merge(update(v->left, l, m, a, b, carry, f, x),
                     update(v->right, m, r, a, b, carry, f, x));
    }
};

template <monoid::LazyMonoid M>
using PersistentLazySegmentTree = persistent_lazy_segtree<M>;
