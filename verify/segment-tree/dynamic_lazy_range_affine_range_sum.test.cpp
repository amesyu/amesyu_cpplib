#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum_large_array"
#include "../../src/segment-tree/DynamicLazySegmentTree.hpp"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
using AffineSum = monoid::RangeAffineSum<mint>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    dynamic_lazy_segtree<AffineSum, int> seg(n, [](int l, int r) { return AffineSum::S{0, r - l}; });
    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        if (t == 0) {
            int b, c;
            std::cin >> b >> c;
            seg.apply(l, r, {b, c});
        } else {
            std::cout << seg.prod(l, r).sum << '\n';
        }
    }
}
