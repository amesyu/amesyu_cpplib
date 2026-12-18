#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"
#include "../../src/fenwick-tree/DynamicFenwickTree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    DynamicFenwickTree<long long> bit(n);
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        bit.add(i, x);
    }
    while (q--) {
        int t, a, b;
        std::cin >> t >> a >> b;
        if (t == 0) bit.add(a, b);
        else std::cout << bit.sum(a, b) << '\n';
    }
}
