#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief SegmentTreeBeats
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/SegmentTreeBeats.hpp
 * @date 2026-12-22 02:19 (JST)
 * @commit 165d89b
 */
template <monoid::BeatsMonoid M>
struct segtree_beats {
    using S = typename M::S;
    using F = typename M::F;

    segtree_beats() : segtree_beats(0) {}
    segtree_beats(int n)
        : _n(n), size(std::bit_ceil(unsigned(std::max(n, 1)))),
          log(std::countr_zero(unsigned(size))), d(2 * size, M::e()), lz(size, M::id()) {
        assert(n >= 0);
    }

    segtree_beats(const std::vector<S>& v) : segtree_beats(int(v.size())) {
        std::copy(v.begin(), v.end(), d.begin() + size);
        for (int i = size - 1; i >= 1; --i) update(i);
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        push_path(p);
        d[p] = std::move(x);
        for (p >>= 1; p; p >>= 1) update(p);
    }

    S get(int p) {
        assert(0 <= p && p < _n);
        p += size;
        push_path(p);
        return d[p];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return M::e();
        if (l == 0 && r == _n) return all_prod();
        l += size;
        r += size;
        push_range(l, r);

        // 左端から取れる最大の整列区間を飛び、残りは右端から取る。
        S sml = M::e(), smr = M::e();
        while ((l & -l) <= r - l) {
            sml = M::op(sml, d[l >> std::countr_zero(unsigned(l))]);
            l += l & -l;
        }
        while (l < r) {
            smr = M::op(d[(r >> std::countr_zero(unsigned(r))) - 1], smr);
            r &= r - 1;
        }
        return M::op(sml, smr);
    }

    S all_prod() const { return d[1]; }

    void apply(int p, F f) {
        assert(0 <= p && p < _n);
        p += size;
        push_path(p);
        all_apply(p, f);
        for (p >>= 1; p; p >>= 1) update(p);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;

        l += size;
        r += size;

        push_range(l, r);
        has_lazy = true;
        int a = l, b = r;
        while (a < b) {
            if (a & 1) all_apply(a++, f);
            if (b & 1) all_apply(--b, f);
            a >>= 1;
            b >>= 1;
        }

        // 両端の共通祖先は一度だけ再計算する。
        int left = std::countr_zero(unsigned(l)), right = std::countr_zero(unsigned(r));
        int common = std::bit_width(unsigned(l ^ (r - 1)));
        for (int i = left + 1; i < common; ++i) update(l >> i);
        for (int i = right + 1; i < common; ++i) update((r - 1) >> i);
        for (int i = std::max(common, std::min(left, right) + 1); i <= log; ++i)
            update(l >> i);
    }

    template <bool (*g)(S)> int max_right(int l) {
        return max_right(l, [](S x) { return g(x); });
    }
    template <class G> int max_right(int l, G g) {
        assert(0 <= l && l <= _n);
        assert(g(M::e()));
        if (l == _n) return _n;
        l += size;
        push_path(l);
        S sm = M::e();
        do {
            l >>= std::countr_zero(unsigned(l));
            S next = M::op(sm, d[l]);
            if (!g(next)) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    next = M::op(sm, d[l]);
                    if (g(next)) {
                        sm = std::move(next);
                        l++;
                    }
                }
                return l - size;
            }
            sm = std::move(next);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    template <bool (*g)(S)> int min_left(int r) {
        return min_left(r, [](S x) { return g(x); });
    }
    template <class G> int min_left(int r, G g) {
        assert(0 <= r && r <= _n);
        assert(g(M::e()));
        if (r == 0) return 0;
        r += size;
        push_path(r - 1);
        S sm = M::e();
        do {
            r = std::max(1, (r >> std::countr_zero(unsigned(r))) - 1);
            S next = M::op(d[r], sm);
            if (!g(next)) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    next = M::op(d[r], sm);
                    if (g(next)) {
                        sm = std::move(next);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            sm = std::move(next);
        } while ((r & -r) != r);
        return 0;
    }

  private:
    int _n, size, log;
    std::vector<S> d;
    std::vector<F> lz;
    bool has_lazy = false;

    void push_path(int p) {
        if (has_lazy)
            for (int i = log; i >= 1; --i) push(p >> i);
    }

    void push_range(int l, int r) {
        if (!has_lazy) return;
        int left = std::countr_zero(unsigned(l)), right = std::countr_zero(unsigned(r));
        int common = std::bit_width(unsigned(l ^ (r - 1)));
        for (int i = log; i >= std::max(common, std::min(left, right) + 1); --i)
            push(l >> i);
        for (int i = common - 1; i > left; --i) push(l >> i);
        for (int i = common - 1; i > right; --i) push((r - 1) >> i);
    }

    void update(int k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
    void all_apply(int k, const F& f) {
        d[k] = M::mapping(f, d[k]);
        if (k >= size) {
            assert(!d[k].fail);
            return;
        }
        lz[k] = M::composition(f, lz[k]);
        if (d[k].fail) {
            // 合成済みの作用を子に伝播し、両方の結果から区間積を復元する。
            push(k);
            update(k);
        }
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = M::id();
    }
};

template <monoid::BeatsMonoid M>
using SegmentTreeBeats = segtree_beats<M>;
