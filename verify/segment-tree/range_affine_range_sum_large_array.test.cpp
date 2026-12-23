#define PROBLEM "https://judge.yosupo.jp/problem/range_affine_range_sum_large_array"
#include "../../src/segment-tree/CompressedLazySegmentTree.hpp"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
using AffineSum = monoid::RangeAffineSum<mint>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<std::array<int, 5>> queries(q);
    compressed_lazy_segtree<AffineSum, int> seg;
    for (auto& [t, l, r, b, c] : queries) {
        std::cin >> t >> l >> r;
        if (t == 0) std::cin >> b >> c;
        seg.add_range(l, r);
    }
    seg.build([](int l, int r) { return AffineSum::S{0, r - l}; });
    for (auto [t, l, r, b, c] : queries) {
        if (t == 0) seg.apply(l, r, {b, c});
        else std::cout << seg.prod(l, r).sum << '\n';
    }
}
