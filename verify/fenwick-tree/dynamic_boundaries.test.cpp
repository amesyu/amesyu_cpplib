#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/fenwick-tree/DynamicFenwickTree.hpp"
#include "../../src/segment-tree/SegmentTree.hpp"
#include "../../src/monoid/Sum.hpp"

using ll = long long;
bool zero(ll x) { return x == 0; }

void test() {
    DynamicFenwickTree<> sparse(LLONG_MIN, LLONG_MAX);
    assert(sparse.max_right<zero>(-1) == LLONG_MAX);
    assert(sparse.min_left<zero>(-1) == LLONG_MIN);
    sparse.add(LLONG_MIN, 3);
    sparse.set(LLONG_MAX - 1, 8);
    sparse.add(LLONG_MIN, -1);
    assert(sparse.max_right<zero>(0) == LLONG_MAX - 1);
    assert(sparse.min_left<zero>(0) == LLONG_MIN + 1);
    assert(sparse.sum(LLONG_MIN, LLONG_MAX) == 10 && sparse.key_count() == 2);
    constexpr int n = 50000;
    std::mt19937 rng(123);
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    for (int mode = 0; mode < 3; ++mode) {
        if (mode == 1) std::reverse(order.begin(), order.end());
        if (mode == 2) std::shuffle(order.begin(), order.end(), rng);
        DynamicFenwickTree<ll, int> tree(-n, n);
        segtree<monoid::Sum<>> ref(2 * n);
        for (int p : order) {
            int k = 2 * p, x = rng() % 25;
            tree.add(k - n, x);
            ref.set(k, x);
            if (rng() % 3 == 0) {
                tree.set(k - n, 1);
                ref.set(k, 1);
            }
            int l = rng() % (2 * n + 1), r = rng() % (2 * n + 1);
            if (l > r) std::swap(l, r);
            auto pred = [limit = int(rng() % 5000)](ll s) { return s <= limit; };
            assert(tree.sum(l - n, r - n) == ref.prod(l, r));
            assert(tree.max_right(l - n, pred) == ref.max_right(l, pred) - n);
            assert(tree.min_left(r - n, pred) == ref.min_left(r, pred) - n);
        }
        assert(tree.key_count() == n);
    }
}

int main() {
    test();
    ll a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
