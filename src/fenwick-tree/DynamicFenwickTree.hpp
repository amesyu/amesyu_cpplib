#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Dynamic Fenwick Tree (座標の事前登録不要、一点更新・区間和・境界探索)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/fenwick-tree/DynamicFenwickTree.hpp
 * @date 2026-12-18 23:15 (JST)
 * @commit f713eb2
 */
// 幅固定の多分岐木。各ブロックの子の和を小さな Fenwick 木に格納する。
template <class T = long long, std::integral Index = long long>
struct DynamicFenwickTree {
    explicit DynamicFenwickTree(Index n = std::numeric_limits<Index>::max())
        : DynamicFenwickTree(0, n) {}

    DynamicFenwickTree(Index l, Index r) : lo(l), hi(r), blocks(1) { assert(l <= r); }

    int key_count() const { return keys; }

    void add(Index p, T x) { update(p, x, false); }
    void set(Index p, T x) { update(p, x, true); }

    // FenwickTree と同様に [lo, r) の和を返す。
    T get(Index r) const {
        assert(lo <= r && r <= hi);
        if (r == lo) return T(0);
        T acc = 0;
        int v = root;
        for (int h = height;; --h) {
            const auto& b = blocks[v];
            int i = b.rank(r);
            acc += b.prefix(i);
            if (!h || i == b.n) return acc;
            v = b.child[i];
        }
    }

    T sum(Index l, Index r) const {
        assert(lo <= l && l <= r && r <= hi);
        return get(r) - get(l);
    }

    template <class G> Index max_right(Index l, G g) const {
        assert(lo <= l && l <= hi && g(T(0)));
        T base = get(l);
        return first([&](Index p, T s) { return p >= l && !g(s - base); });
    }

    template <bool (*g)(T)> Index max_right(Index l) const { return max_right(l, g); }

    template <class G> Index min_left(Index r, G g) const {
        assert(lo <= r && r <= hi && g(T(0)));
        T end = get(r);
        if (g(end)) return lo;
        Index p = first([&](Index k, T s) { return k >= r || g(end - s); });
        assert(p < r);
        return p + 1;
    }

    template <bool (*g)(T)> Index min_left(Index r) const { return min_left(r, g); }

  private:
    static constexpr int width = 32;
    struct Block {
        int n = 0;
        std::array<Index, width> key{}; // 葉では更新座標、内部では各子の最大座標
        std::array<T, width> bit{};
        std::array<int, width> child{};

        Index last() const { return key[n - 1]; }

        int rank(Index p) const {
            return std::lower_bound(key.begin(), key.begin() + n, p) - key.begin();
        }

        T prefix(int i) const {
            T s = 0;
            for (; i; i &= i - 1) s += bit[i - 1];
            return s;
        }

        void add(int i, T x) {
            for (; i < n; i |= i + 1) bit[i] += x;
        }

        // 挿入時だけブロック内の BIT を元の配列に戻してから再構築する。
        void insert(int i, Index p, T x, int link) {
            assert(n < width);
            for (int j = n - 1; j >= 0; --j) {
                int k = j | (j + 1);
                if (k < n) bit[k] -= bit[j];
            }
            for (int j = n; j > i; --j) {
                key[j] = key[j - 1];
                bit[j] = bit[j - 1];
                child[j] = child[j - 1];
            }
            key[i] = p;
            bit[i] = x;
            child[i] = link;
            ++n;
            for (int j = 0; j < n; ++j) {
                int k = j | (j + 1);
                if (k < n) bit[k] += bit[j];
            }
        }
    };

    Index lo, hi;
    int root = 0, height = 0, keys = 0;
    std::deque<Block> blocks;

    void update(Index p, T x, bool assign) {
        assert(lo <= p && p < hi);
        if (blocks[root].n == width) {
            int old = root;
            root = new_block();
            blocks[root].insert(0, blocks[old].last(), blocks[old].prefix(width), old);
            split(blocks[root], 0);
            ++height;
        }
        update(root, height, p, x, assign);
    }

    // 葉で差分を求め、戻りながら各ブロックの和に反映する。
    T update(int v, int h, Index p, T x, bool assign) {
        auto& b = blocks[v];
        int i = b.rank(p);
        if (!h) {
            if (i == b.n || b.key[i] != p) {
                b.insert(i, p, x, -1);
                ++keys;
                return x;
            }
            if (assign) x -= b.prefix(i + 1) - b.prefix(i);
        } else {
            if (i == b.n) --i;
            if (blocks[b.child[i]].n == width) {
                split(b, i);
                if (b.key[i] < p) ++i;
            }
            b.key[i] = std::max(b.key[i], p);
            x = update(b.child[i], h - 1, p, x, assign);
        }
        b.add(i, x);
        return x;
    }

    int new_block() {
        blocks.emplace_back();
        return int(blocks.size()) - 1;
    }

    // 2 冪幅の BIT は後半の末尾だけが前半の和を含む。
    void split(Block& parent, int i) {
        constexpr int half = width / 2;
        int id = new_block();
        auto& a = blocks[parent.child[i]];
        auto& b = blocks[id];
        a.n = b.n = half;
        std::copy_n(a.key.begin() + half, half, b.key.begin());
        std::copy_n(a.child.begin() + half, half, b.child.begin());
        std::copy_n(a.bit.begin() + half, half, b.bit.begin());
        b.bit[half - 1] -= a.bit[half - 1];
        parent.key[i] = a.last();
        T right = b.bit[half - 1];
        for (int j = i; j < parent.n; j |= j + 1) parent.bit[j] -= right;
        parent.insert(i + 1, b.last(), right, id);
    }

    // 座標 p と p までの累積和で判定し、初めて真となる更新座標を返す。
    template <class Test> Index first(Test test) const {
        int v = root;
        T acc = 0;
        for (int h = height;; --h) {
            const auto& b = blocks[v];
            int i = 0;
            for (int step = std::bit_floor(unsigned(b.n)); step; step >>= 1) {
                int j = i + step;
                if (j > b.n) continue;
                T s = acc + b.bit[j - 1];
                if (!test(b.key[j - 1], s)) {
                    i = j;
                    acc = s;
                }
            }
            if (i == b.n) return hi;
            if (!h) return b.key[i];
            v = b.child[i];
        }
    }
};
