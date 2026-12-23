#define PROBLEM "https://judge.yosupo.jp/problem/count_points_in_triangle"
#include "../../src/geometry/CountPointsInTriangles.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    std::cin >> n;
    std::vector<geometry::Point<geometry::Integer>> a(n);
    for (auto& p : a) std::cin >> p.x >> p.y;
    std::cin >> m;
    std::vector<geometry::Point<geometry::Integer>> b(m);
    for (auto& p : b) std::cin >> p.x >> p.y;
    geometry::CountPointsInTriangles counter(a, b);
    std::cin >> q;
    while (q--) {
        int i, j, k;
        std::cin >> i >> j >> k;
        std::cout << counter.query(i, j, k) << '\n';
    }
}
