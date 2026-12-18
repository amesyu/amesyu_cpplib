#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"
#include <cassert>
#include <bits/stdc++.h>
#include "../../src/segment-tree/DisjointSparseTable.hpp"

struct Min {
    using S = int;
    static S op(S a, S b) { return std::min(a, b); }
    static S e() { return INT_MAX; }
};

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
