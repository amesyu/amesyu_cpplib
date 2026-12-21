#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"
#include "../../src/segment-tree/SegmentTreeBeats.hpp"

using ll = long long;

struct RangeChminChmaxAddSum {
    static constexpr ll inf = 1LL << 60;
    struct S {
        ll sum, mn, mx, mn2 = inf, mx2 = -inf;
        int len, nmin, nmax;
        bool fail = false;

        S(ll x = 0, int n = 1) : sum(x * n), mn(x), mx(x), len(n), nmin(n), nmax(n) {}
    };

    static S e() { return {0, 0}; }
    static S op(const S& a, const S& b) {
        if (!a.len) return b;
        if (!b.len) return a;
        S x(0, a.len + b.len);
        x.sum = a.sum + b.sum;
        x.mn = std::min(a.mn, b.mn);
        x.mx = std::max(a.mx, b.mx);
        x.mn2 = std::min(a.mn == x.mn ? a.mn2 : a.mn, b.mn == x.mn ? b.mn2 : b.mn);
        x.mx2 = std::max(a.mx == x.mx ? a.mx2 : a.mx, b.mx == x.mx ? b.mx2 : b.mx);
        x.nmin = (a.mn == x.mn ? a.nmin : 0) + (b.mn == x.mn ? b.nmin : 0);
        x.nmax = (a.mx == x.mx ? a.nmax : 0) + (b.mx == x.mx ? b.nmax : 0);
        return x;
    }

    struct F {
        ll add = 0, lo = -inf, hi = inf;
        ll operator()(ll x) const { return std::clamp(x + add, lo, hi); }
    };

    static F id() { return {}; }
    static F composition(F f, F g) { return {g.add + f.add, f(g.lo), f(g.hi)}; }
    static S mapping(F f, S x) {
        if (!x.len || (!f.add && f.lo <= x.mn && x.mx <= f.hi)) return x;
        ll mn = f(x.mn), mx = f(x.mx);
        if (mn == mx) return {mn, x.len};
        ll mn2 = f(x.mn2), mx2 = f(x.mx2);
        // 異なる値が端で合流すると、更新後の個数を確定できない。
        if (mn == mn2 || mx == mx2) {
            x.fail = true;
            return x;
        }
        x.sum += (mn - x.mn) * x.nmin + (mx - x.mx) * x.nmax
               + f.add * (x.len - x.nmin - x.nmax);
        x.mn = mn;
        x.mx = mx;
        x.mn2 = mn2;
        x.mx2 = mx2;
        return x;
    }
};

using M = RangeChminChmaxAddSum;
static_assert(monoid::BeatsMonoid<M>);

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<M::S> a(n);
    for (auto& s : a) {
        ll x;
        std::cin >> x;
        s = {x};
    }
    segtree_beats<M> seg(a);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 3) {
            std::cout << seg.prod(l, r).sum << '\n';
        } else {
            ll x;
            std::cin >> x;
            if (t == 0) seg.apply(l, r, {.hi = x});
            if (t == 1) seg.apply(l, r, {.lo = x});
            if (t == 2) seg.apply(l, r, {.add = x});
        }
    }
}
