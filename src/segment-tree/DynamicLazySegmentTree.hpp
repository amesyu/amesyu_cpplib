#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief DynamicLazySegmentTree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/DynamicLazySegmentTree.hpp
 * @date 2026-12-23 18:15 (JST)
 * @commit e5eadce
 */
// 座標全体を区間に分けて AVL 木で持ち, 更新の端点で区間を分割する. init(a, b) は [a, b) の初期値の積.
template <monoid::LazyMonoid M, std::integral Key = long long>
struct dynamic_lazy_segtree {
    using S = typename M::S;
    using F = typename M::F;
    using Init = std::function<S(Key, Key)>;

    dynamic_lazy_segtree(Key n, Init init) : dynamic_lazy_segtree(0, n, std::move(init)) {}

    dynamic_lazy_segtree(Key l, Key r, Init init) : lo(l), hi(r), init(std::move(init)) {
        assert(l <= r);
        if (l < r) root = new_node(l, r, M::id());
    }

    void set(Key p, S x) {
        assert(lo <= p && p < hi);
        // 長さ 1 の区間は分割されないので, act と無関係な値を持ってよい.
        update(p, p + 1, [&](Node& t) { t.value = t.prod = x; });
    }

    S get(Key p) const {
        assert(lo <= p && p < hi);
        return prod(p, p + 1);
    }

    void apply(Key p, F f) {
        assert(lo <= p && p < hi);
        apply(p, p + 1, std::move(f));
    }

    void apply(Key l, Key r, F f) {
        assert(lo <= l && l <= r && r <= hi);
        if (l < r) update(l, r, [&](Node& t) { t.apply(f); });
    }

    S prod(Key l, Key r) const {
        assert(lo <= l && l <= r && r <= hi);
        return l == r ? M::e() : query(root, lo, hi, l, r, M::id());
    }

    S all_prod() const { return product(root); }

    int node_count() const { return int(nodes.size()); }

    template <class G> Key max_right(Key l, G g) const {
        assert(lo <= l && l <= hi && g(M::e()));
        S acc = M::e();
        return search<false>(root, lo, hi, l, hi, M::id(), acc, g).value_or(hi);
    }

    template <bool (*g)(S)> Key max_right(Key l) const { return max_right(l, g); }

    template <class G> Key min_left(Key r, G g) const {
        assert(lo <= r && r <= hi && g(M::e()));
        S acc = M::e();
        return search<true>(root, lo, hi, lo, r, M::id(), acc, g).value_or(lo);
    }

    template <bool (*g)(S)> Key min_left(Key r) const { return min_left(r, g); }

  private:
    // 区間 [l, r) の値は mapping(act, init(l, r)). lazy は子に未伝播の作用.
    struct Node {
        Key l, r;
        S value, prod;
        F act, lazy = M::id();
        int child[2] = {-1, -1};
        int height = 1;
        bool has_lazy = false;

        void apply(const F& f) {
            value = M::mapping(f, value);
            prod = M::mapping(f, prod);
            act = M::composition(f, act);
            lazy = M::composition(f, lazy);
            has_lazy = true;
        }
    };

    Key lo, hi;
    Init init;
    int root = -1;
    std::vector<Node> nodes;

    int new_node(Key l, Key r, const F& act) {
        S x = M::mapping(act, init(l, r));
        nodes.push_back({l, r, x, x, act});
        return int(nodes.size()) - 1;
    }

    int height(int v) const { return v == -1 ? 0 : nodes[v].height; }

    S product(int v) const { return v == -1 ? M::e() : nodes[v].prod; }

    void pull(int v) {
        Node& t = nodes[v];
        auto [x, y] = t.child;
        t.height = 1 + std::max(height(x), height(y));
        t.prod = M::op(M::op(product(x), t.value), product(y));
    }

    void push(int v) {
        Node& t = nodes[v];
        if (!t.has_lazy) return;
        for (int c : t.child)
            if (c != -1) nodes[c].apply(t.lazy);
        t.lazy = M::id();
        t.has_lazy = false;
    }

    // dir 側の子を新しい根にする. 両者の作用は伝播済み.
    int rotate(int v, int dir) {
        int u = nodes[v].child[dir];
        nodes[v].child[dir] = nodes[u].child[1 - dir];
        nodes[u].child[1 - dir] = v;
        pull(v);
        pull(u);
        return u;
    }

    // dir 側の部分木に 1 ノード挿入した後の v を直す. 回転するノードは挿入時に通り, 伝播済み.
    int balance(int v, int dir) {
        int u = nodes[v].child[dir];
        if (height(u) <= height(nodes[v].child[1 - dir]) + 1) {
            pull(v);
            return v;
        }
        if (height(nodes[u].child[1 - dir]) > height(nodes[u].child[dir]))
            nodes[v].child[dir] = rotate(u, 1 - dir);
        return rotate(v, dir);
    }

    int insert_front(int v, int u) {
        if (v == -1) return u;
        push(v);
        nodes[v].child[0] = insert_front(nodes[v].child[0], u);
        return balance(v, 0);
    }

    bool is_boundary(Key p) const {
        for (int v = root; v != -1;) {
            const Node& t = nodes[v];
            if (t.l < p && p < t.r) return false;
            if (p == t.l || p == t.r) return true;
            v = t.child[p > t.r];
        }
        return true;
    }

    // p を内部に含む区間を p で分ける. nodes の再確保に備え, 参照は再帰をまたがない.
    int split(int v, Key p) {
        push(v);
        int dir = p > nodes[v].l;
        if (dir && p < nodes[v].r) {
            F act = nodes[v].act;
            int u = new_node(p, nodes[v].r, act);
            nodes[v].r = p;
            nodes[v].value = M::mapping(act, init(nodes[v].l, p));
            nodes[v].child[1] = insert_front(nodes[v].child[1], u);
        } else {
            int c = split(nodes[v].child[dir], p);
            nodes[v].child[dir] = c;
        }
        return balance(v, dir);
    }

    template <class G> void update(Key l, Key r, const G& g) {
        for (Key p : {l, r})
            if (!is_boundary(p)) root = split(root, p);
        update(root, lo, hi, l, r, g);
    }

    // 部分木 v は [a, b) を覆い, l と r は区間の境界になっている.
    template <class G> void update(int v, Key a, Key b, Key l, Key r, const G& g) {
        if (v == -1 || r <= a || b <= l) return;
        if (l <= a && b <= r) {
            g(nodes[v]);
            return;
        }
        push(v);
        Node& t = nodes[v];
        update(t.child[0], a, t.l, l, r, g);
        update(t.child[1], t.r, b, l, r, g);
        if (l <= t.l && t.r <= r) {
            Node own{t.l, t.r, t.value, t.value, t.act};
            g(own);
            t.value = own.value;
            t.act = own.act;
        }
        pull(v);
    }

    F compose(int v, const F& carry) const {
        return nodes[v].has_lazy ? M::composition(carry, nodes[v].lazy) : carry;
    }

    // ノード v の区間のうち [a, b) の積. 一部だけなら初期値から求める.
    S piece(int v, Key a, Key b, const F& carry) const {
        const Node& t = nodes[v];
        if (a == t.l && b == t.r) return M::mapping(carry, t.value);
        return M::mapping(M::composition(carry, t.act), init(a, b));
    }

    // 祖先の未伝播の作用 carry を引数で渡し, 取得では木を変更しない.
    S query(int v, Key a, Key b, Key l, Key r, const F& carry) const {
        if (v == -1 || r <= a || b <= l) return M::e();
        const Node& t = nodes[v];
        if (l <= a && b <= r) return M::mapping(carry, t.prod);
        F next = compose(v, carry);
        if (r <= t.l) return query(t.child[0], a, t.l, l, r, next);
        if (t.r <= l) return query(t.child[1], t.r, b, l, r, next);
        S left = query(t.child[0], a, t.l, l, r, next);
        left = M::op(left, piece(v, std::max(l, t.l), std::min(r, t.r), carry));
        return M::op(left, query(t.child[1], t.r, b, l, r, next));
    }

    // 走査方向に合わせて積を伸ばし, 初めて条件を満たさなくなる境界を返す.
    template <bool Reverse, class G>
    std::optional<Key> search(int v, Key a, Key b, Key l, Key r, const F& carry, S& acc,
                              G& g) const {
        if (v == -1 || r <= a || b <= l) return std::nullopt;
        const Node& t = nodes[v];
        auto join = [&](const S& x) { return Reverse ? M::op(x, acc) : M::op(acc, x); };
        auto accept = [&](const S& x) {
            S next = join(x);
            if (!g(next)) return false;
            acc = std::move(next);
            return true;
        };
        if (l <= a && b <= r && accept(M::mapping(carry, t.prod))) return std::nullopt;
        F next = compose(v, carry);
        auto visit = [&](int dir) {
            return search<Reverse>(t.child[dir], dir ? t.r : a, dir ? b : t.l, l, r, next, acc, g);
        };
        if (auto boundary = visit(Reverse)) return boundary;
        Key x = std::max(l, t.l), y = std::min(r, t.r);
        if (x < y && !accept(piece(v, x, y, carry))) {
            // 区間の途中の境界を二分探索する.
            Key ok = Reverse ? y : x, ng = Reverse ? x : y;
            while (true) {
                Key m = std::midpoint(ok, ng);
                if (m == ok) return ok;
                (g(join(Reverse ? piece(v, m, y, carry) : piece(v, x, m, carry))) ? ok : ng) = m;
            }
        }
        return visit(!Reverse);
    }
};

template <monoid::LazyMonoid M, std::integral Key = long long>
using DynamicLazySegmentTree = dynamic_lazy_segtree<M, Key>;
