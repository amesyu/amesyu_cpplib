#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/segment-tree/SegmentTree.hpp"
#include "../../src/segment-tree/LazySegmentTree.hpp"
#include "../../src/segment-tree/DynamicSegmentTree.hpp"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/monoid/Sum.hpp"

using ll = long long;
using M = monoid::RangeAffineSum<>;

void test() {
    std::mt19937 rng(418);
    for (int n : {0, 1, 2, 3, 7, 8, 9, 31, 32, 33, 128, 251}) {
        std::vector<ll> a(n);
        for (ll& x : a) x = rng() % 7;
        segtree<monoid::Sum<>> seg(a);
        dynamic_segtree<monoid::Sum<>> sparse(a);
        std::vector<M::S> init;
        for (ll x : a) init.push_back({x});
        lazy_segtree<M> lazy(init);
        for (int it = 0; it < 1500; ++it) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (it % 5 == 0) l = 0, r = n;
            ll value = rng() % 7;
            bool add = rng() % 2;
            lazy.apply(l, r, add ? M::add(value) : M::set(value));
            for (int i = l; i < r; ++i) {
                a[i] = add ? a[i] + value : value;
                seg.set(i, a[i]);
                sparse.set(i, a[i]);
            }
            l = rng() % (n + 1);
            r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            if (it % 3 == 0) l = 0, r = n;
            ll sum = std::accumulate(a.begin() + l, a.begin() + r, 0LL);
            assert(seg.prod(l, r) == sum && lazy.prod(l, r).sum == sum);
            assert(sparse.prod(l, r) == sum);
            ll limit = rng() % 100, acc = 0;
            auto pred = [&](ll s) { return s <= limit; };
            auto check = [&](M::S s) { return pred(s.sum); };
            int x = l, y = r;
            while (x < n && pred(acc + a[x])) acc += a[x++];
            acc = 0;
            while (y && pred(acc + a[y - 1])) acc += a[--y];
            assert(seg.max_right(l, pred) == x && lazy.max_right(l, check) == x);
            assert(seg.min_left(r, pred) == y && lazy.min_left(r, check) == y);
            assert(sparse.max_right(l, pred) == x && sparse.min_left(r, pred) == y);
        }
    }
}

int main() {
    test();
    ll a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
