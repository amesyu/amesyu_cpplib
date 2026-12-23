#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"
#include "../../src/geometry/ArgSort.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<geometry::Point<geometry::Integer>> p(n);
    for (auto& v : p) std::cin >> v.x >> v.y;
    geometry::arg_sort(p);
    for (auto v : p) std::cout << v.x << ' ' << v.y << '\n';
}
