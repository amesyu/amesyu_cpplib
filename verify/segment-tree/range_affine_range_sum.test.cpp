#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum"
#include <cassert>
#include <bits/stdc++.h>
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/segment-tree/LazySegmentTree.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
using AffineSum = monoid::RangeAffineSum<mint>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<AffineSum::S> v(n);
    for (auto& s : v) {
        long long a;
        std::cin >> a;
        s = {a, 1};
    }
    lazy_segtree<AffineSum> seg(v);
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            long long b, c;
            std::cin >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            std::cout << seg.prod(l, r).sum << '\n';
        }
    }
}
