#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <cassert>
#include <bits/stdc++.h>
#include "../../src/monoid/Min.hpp"
#include "../../src/segment-tree/DisjointSparseTable.hpp"

using Min = monoid::Min<int>;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (auto& x : a) std::cin >> x;
    DisjointSparseTable<Min> dst(a);
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << dst.prod(l, r) << '\n';
    }
}
