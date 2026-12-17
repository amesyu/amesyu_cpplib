#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 永続遅延セグメント木 (set / apply は新しい版を返す)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
struct persistent_lazy_segtree {
    explicit persistent_lazy_segtree(int n = 0) : persistent_lazy_segtree(std::vector<S>(n, e())) {}

    explicit persistent_lazy_segtree(const std::vector<S>& a) : n(a.size()), root(build(a, 0, n)) {}

    S all_prod() const { return root ? root->value : e(); }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return query(root, 0, n, l, r, id());
    }

    S get(int p) const { return prod(p, p + 1); }

    persistent_lazy_segtree set(int p, S x) const {
        assert(0 <= p && p < n);
        auto res = *this;
        res.root = update(root, 0, n, p, p + 1, id(), id(), &x);
        return res;
    }

    persistent_lazy_segtree apply(int p, F f) const { return apply(p, p + 1, f); }

    persistent_lazy_segtree apply(int l, int r, F f) const {
        assert(0 <= l && l <= r && r <= n);
        auto res = *this;
        if (l < r) res.root = update(root, 0, n, l, r, id(), f, nullptr);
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
        return std::make_shared<Node>(Node{op(left->value, right->value), id(), left, right});
    }

    static Ptr build(const std::vector<S>& a, int l, int r) {
        if (l == r) return {};
        if (l + 1 == r) return std::make_shared<Node>(Node{a[l], id(), {}, {}});
        int m = (l + r) / 2;
        return merge(build(a, l, m), build(a, m, r));
    }

    // 祖先の未伝播の作用は引数で渡し, 既存のノードには書き込まない.
    static S query(const Ptr& v, int l, int r, int a, int b, F carry) {
        if (b <= l || r <= a) return e();
        if (a <= l && r <= b) return mapping(carry, v->value);
        int m = (l + r) / 2;
        carry = composition(carry, v->lazy);
        return op(query(v->left, l, m, a, b, carry), query(v->right, m, r, a, b, carry));
    }

    static Ptr update(const Ptr& v, int l, int r, int a, int b, F carry, F f, const S* x) {
        if (b <= l || r <= a || (a <= l && r <= b)) {
            if (a <= l && r <= b) {
                if (x) return std::make_shared<Node>(Node{*x, id(), {}, {}});
                carry = composition(f, carry);
            }
            return std::make_shared<Node>(
                Node{mapping(carry, v->value), composition(carry, v->lazy), v->left, v->right});
        }
        int m = (l + r) / 2;
        carry = composition(carry, v->lazy);
        return merge(update(v->left, l, m, a, b, carry, f, x),
                     update(v->right, m, r, a, b, carry, f, x));
    }
};
template <class S, S (*op)(S, S), S (*e)(), class F, S (*mapping)(F, S), F (*composition)(F, F),
          F (*id)()>
using PersistentLazySegmentTree = persistent_lazy_segtree<S, op, e, F, mapping, composition, id>;
