#define PROBLEM "https://judge.yosupo.jp/problem/rectangle_sum"
#include "../../src/data-structure/RectangleSum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    RectangleSum<int, long long> rs;
    for (int i = 0; i < n; ++i) {
        int x, y, w;
        std::cin >> x >> y >> w;
        rs.add(x, y, w);
    }
    for (int i = 0; i < q; ++i) {
        int l, d, r, u;
        std::cin >> l >> d >> r >> u;
        rs.query(l, r, d, u);
    }
    for (auto ans : rs.run()) std::cout << ans << '\n';
}
