#define PROBLEM "https://judge.yosupo.jp/problem/static_rectangle_add_rectangle_sum"
#include "../../src/data-structure/StaticRectangleAddRectangleSum.hpp"
#include "../../src/math/ModInt.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    StaticRectangleAddRectangleSum<int, ModInt<998244353>> rs;
    for (int i = 0; i < n; ++i) {
        int l, d, r, u, w;
        std::cin >> l >> d >> r >> u >> w;
        rs.add(l, r, d, u, w);
    }
    for (int i = 0; i < q; ++i) {
        int l, d, r, u;
        std::cin >> l >> d >> r >> u;
        rs.query(l, r, d, u);
    }
    for (auto ans : rs.run()) std::cout << ans << '\n';
}
