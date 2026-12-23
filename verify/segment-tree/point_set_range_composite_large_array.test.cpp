#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite_large_array"
#include "../../src/segment-tree/CompressedSegmentTree.hpp"
#include "../../src/math/ModInt.hpp"

using mint = ModInt<998244353>;
struct Composite {
    struct S { mint a, b; };
    static S op(S l, S r) { return {r.a * l.a, r.a * l.b + r.b}; }
    static S e() { return {1, 0}; }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<std::array<int, 4>> queries(q);
    compressed_segtree<Composite, int> seg;
    for (auto& [t, a, b, c] : queries) {
        std::cin >> t >> a >> b >> c;
        if (t == 0) seg.add_key(a);
    }
    seg.build();
    for (auto [t, a, b, c] : queries) {
        if (t == 0) {
            seg.set(a, {b, c});
        } else {
            auto s = seg.prod(a, b);
            std::cout << s.a * c + s.b << '\n';
        }
    }
}
