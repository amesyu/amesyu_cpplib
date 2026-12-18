#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief Dynamic Segment Tree (AVL 木, 一点更新・区間積 O(log N), 空間 O(N))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/DynamicSegmentTree.hpp
 * @date 2026-12-18 23:15 (JST)
 * @commit f713eb2
 */
// N は set された異なる座標数. 未設定の座標の値は e().
template <monoid::Monoid M, std::integral Index = long long>
struct dynamic_segtree {
    using S = typename M::S;

    explicit dynamic_segtree(Index n = std::numeric_limits<Index>::max()) : dynamic_segtree(0, n) {}

    dynamic_segtree(Index l, Index r) : lo(l), hi(r) { assert(l <= r); }

    explicit dynamic_segtree(const std::vector<S>& a) : dynamic_segtree(Index(a.size())) {
        root = build(a, 0, int(a.size()));
    }

    void set(Index p, S x) {
        assert(lo <= p && p < hi);
        root = insert(root, p, x);
    }

    S get(Index p) const {
        assert(lo <= p && p < hi);
        int v = root;
        while (v != -1) {
            const Node& t = nodes[v];
            if (t.key == p) return t.value;
            v = t.child[p > t.key];
        }
        return M::e();
    }

    S prod(Index l, Index r) const {
        assert(lo <= l && l <= r && r <= hi);
        if (l == r) return M::e();
        return query(root, lo, hi, l, r);
    }

    S all_prod() const { return product(root); }

    int node_count() const { return int(nodes.size()); }

    template <class G> Index max_right(Index l, G g) const {
        assert(lo <= l && l <= hi && g(M::e()));
        S acc = M::e();
        return search<false>(root, lo, hi, l, hi, acc, g).value_or(hi);
    }

    template <bool (*g)(S)> Index max_right(Index l) const { return max_right(l, g); }

    template <class G> Index min_left(Index r, G g) const {
        assert(lo <= r && r <= hi && g(M::e()));
        S acc = M::e();
        return search<true>(root, lo, hi, lo, r, acc, g).value_or(lo);
    }

    template <bool (*g)(S)> Index min_left(Index r) const { return min_left(r, g); }

  private:
    struct Node {
        Index key;
        S value, prod;
        int child[2] = {-1, -1};
        int height = 1;
    };

    Index lo, hi;
    int root = -1;
    std::deque<Node> nodes;

    int height(int v) const { return v == -1 ? 0 : nodes[v].height; }

    S product(int v) const { return v == -1 ? M::e() : nodes[v].prod; }

    void pull(int v) {
        Node& t = nodes[v];
        auto [l, r] = t.child;
        t.height = 1 + std::max(height(l), height(r));
        t.prod = M::op(M::op(product(l), t.value), product(r));
    }

    // 配列は座標順なので平衡木を線形時間で構築できる。
    int build(const std::vector<S>& a, int l, int r) {
        if (l == r) return -1;
        int m = std::midpoint(l, r);
        int v = int(nodes.size());
        nodes.push_back({Index(m), a[m], a[m]});
        nodes[v].child[0] = build(a, l, m);
        nodes[v].child[1] = build(a, m + 1, r);
        pull(v);
        return v;
    }

    // dir 側の子を新しい根にする.
    int rotate(int v, int dir) {
        int u = nodes[v].child[dir];
        nodes[v].child[dir] = nodes[u].child[1 - dir];
        nodes[u].child[1 - dir] = v;
        pull(v);
        pull(u);
        return u;
    }

    int insert(int v, Index key, const S& value) {
        if (v == -1) {
            nodes.push_back({key, value, value});
            return int(nodes.size()) - 1;
        }
        Node& t = nodes[v];
        if (key == t.key)
            t.value = value;
        else {
            int dir = key > t.key;
            int u = t.child[dir] = insert(t.child[dir], key, value);
            if (height(u) > height(t.child[1 - dir]) + 1) {
                if (height(nodes[u].child[1 - dir]) > height(nodes[u].child[dir]))
                    t.child[dir] = rotate(u, 1 - dir);
                return rotate(v, dir);
            }
        }
        pull(v);
        return v;
    }

    // 部分木の全キーが [a,b) に入る. 両端にかかる部分木だけを降りる.
    S query(int v, Index a, Index b, Index l, Index r) const {
        if (v == -1 || r <= a || b <= l) return M::e();
        const Node& t = nodes[v];
        if (l <= a && b <= r) return t.prod;
        if (r <= t.key) return query(t.child[0], a, t.key, l, r);
        if (t.key < l) return query(t.child[1], t.key + 1, b, l, r);
        S left = query(t.child[0], a, t.key, l, r);
        S right = query(t.child[1], t.key + 1, b, l, r);
        return M::op(M::op(left, t.value), right);
    }

    // 走査方向に合わせて積を伸ばし, 初めて条件を満たさなくなる境界を返す.
    template <bool Reverse, class G>
    std::optional<Index> search(int v, Index a, Index b, Index l, Index r, S& acc, G& g) const {
        if (v == -1 || r <= a || b <= l) return std::nullopt;
        const Node& t = nodes[v];
        auto accept = [&](const S& x) {
            S next = Reverse ? M::op(x, acc) : M::op(acc, x);
            if (!g(next)) return false;
            acc = std::move(next);
            return true;
        };
        if (l <= a && b <= r && accept(t.prod)) return std::nullopt;
        auto visit = [&](int dir) {
            return search<Reverse>(t.child[dir], dir ? t.key + 1 : a, dir ? b : t.key, l, r, acc,
                                   g);
        };
        if (auto boundary = visit(Reverse)) return boundary;
        if (l <= t.key && t.key < r && !accept(t.value)) return t.key + Index(Reverse);
        return visit(!Reverse);
    }
};

template <monoid::Monoid M, std::integral Index = long long>
using DynamicSegmentTree = dynamic_segtree<M, Index>;
