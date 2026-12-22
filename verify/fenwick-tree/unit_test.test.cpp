#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
// ExFenwickTree (区間加算・区間和), FenwickTree::set のランダムテスト
#include <cassert>
#include <bits/stdc++.h>
#include "../../src/fenwick-tree/FenwickTree.hpp"

int main() {
    std::mt19937 rng(7);
    assert(FenwickTree<long long>(std::vector<int>{}).get(0) == 0);
    for (int it = 0; it < 200; ++it) {
        int n = rng() % 50 + 1;
        ExFenwickTree<long long> ex(n);
        std::vector<int> initial(n);
        for (int& value : initial) value = int(rng() % 2001) - 1000;
        FenwickTree<long long> fw(initial);
        std::vector<long long> a(n, 0), b(initial.begin(), initial.end());
        for (int end = 0; end <= n; ++end)
            assert(fw.get(end) == std::accumulate(b.begin(), b.begin() + end, 0LL));
        for (int q = 0; q < 200; ++q) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            int t = rng() % 3;
            if (t == 0) {
                long long w = (long long)(rng() % 2001) - 1000;
                ex.add(l, r, w);
                for (int i = l; i < r; ++i) a[i] += w;
            } else if (t == 1) {
                int p = rng() % n;
                long long x = (long long)(rng() % 2001) - 1000;
                fw.set(p, x);
                b[p] = x;
            } else {
                assert(ex.sum(l, r) == std::accumulate(a.begin() + l, a.begin() + r, 0LL));
                assert(fw.sum(l, r) == std::accumulate(b.begin() + l, b.begin() + r, 0LL));
            }
        }
    }
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
