#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief Segment Tree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/SegmentTree.hpp
 * @date 2026-12-18 23:15 (JST)
 * @commit f713eb2
 */
template <monoid::Monoid M>
struct segtree {
    using S = typename M::S;

    segtree() : segtree(0) {}
    segtree(int n)
        : _n(n), size(std::bit_ceil(unsigned(std::max(n, 1)))),
          d(2 * size, M::e()) {
        assert(n >= 0);
    }

    segtree(const std::vector<S>& v) : segtree(int(v.size())) {
        std::copy(v.begin(), v.end(), d.begin() + size);
        for (int i = size - 1; i >= 1; --i) update(i);
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        d[p] = std::move(x);
        for (p >>= 1; p; p >>= 1) update(p);
    }

    S get(int p) const {
        assert(0 <= p && p < _n);
        return d[p + size];
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return M::e();
        if (l == 0 && r == _n) return all_prod();
        l += size;
        r += size;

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

    template <bool (*f)(S)> int max_right(int l) const {
        return max_right(l, [](S x) { return f(x); });
    }
    template <class F> int max_right(int l, F f) const {
        assert(0 <= l && l <= _n);
        assert(f(M::e()));
        if (l == _n) return _n;
        l += size;
        S sm = M::e();
        do {
            l >>= std::countr_zero(unsigned(l));
            S next = M::op(sm, d[l]);
            if (!f(next)) {
                while (l < size) {
                    l = (2 * l);
                    next = M::op(sm, d[l]);
                    if (f(next)) {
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

    template <bool (*f)(S)> int min_left(int r) const {
        return min_left(r, [](S x) { return f(x); });
    }
    template <class F> int min_left(int r, F f) const {
        assert(0 <= r && r <= _n);
        assert(f(M::e()));
        if (r == 0) return 0;
        r += size;
        S sm = M::e();
        do {
            r = std::max(1, (r >> std::countr_zero(unsigned(r))) - 1);
            S next = M::op(d[r], sm);
            if (!f(next)) {
                while (r < size) {
                    r = (2 * r + 1);
                    next = M::op(d[r], sm);
                    if (f(next)) {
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
    int _n, size;
    std::vector<S> d;

    void update(int k) { d[k] = M::op(d[2 * k], d[2 * k + 1]); }
};
