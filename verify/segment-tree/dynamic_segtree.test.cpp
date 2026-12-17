#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/segment-tree/DynamicSegmentTree.hpp"
#include "../../src/segment-tree/SegmentTree.hpp"
using namespace std;

long long add(long long a, long long b) {
    return a + b;
}

long long zero() {
    return 0;
}

bool small(long long x) {
    return x < 3;
}

string cat(string a, string b) {
    return a + b;
}

string unit() {
    return {};
}

void test() {
    dynamic_segtree<long long, add, zero> sparse(LLONG_MIN, LLONG_MAX);
    assert(sparse.all_prod() == 0 && sparse.node_count() == 0);
    sparse.set(LLONG_MIN, 3);
    sparse.set(LLONG_MAX - 1, 7);
    sparse.set(LLONG_MIN, 4);
    assert(sparse.prod(LLONG_MIN, 0) == 4 && sparse.get(0) == 0);
    assert(sparse.max_right<small>(0) == LLONG_MAX - 1);
    assert(sparse.min_left<small>(0) == LLONG_MIN + 1);
    assert(sparse.node_count() == 2);

    constexpr int n = 137;
    mt19937 rng(50);
    dynamic_segtree<long long, add, zero> tree(-60, n - 60);
    segtree<long long, add, zero> ref(n);
    for (int it = 0; it < 5000; ++it) {
        int p = rng() % n, val = rng() % 15;
        tree.set(p - 60, val);
        ref.set(p, val);
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) swap(l, r);
        assert(tree.get(p - 60) == val && tree.all_prod() == ref.all_prod());
        assert(tree.prod(l - 60, r - 60) == ref.prod(l, r));
        auto pred = [limit = rng() % 100](long long x) {
            return x <= static_cast<long long>(limit);
        };
        assert(tree.max_right(l - 60, pred) == ref.max_right(l, pred) - 60);
        assert(tree.min_left(r - 60, pred) == ref.min_left(r, pred) - 60);
    }
    DynamicSegmentTree<string, cat, unit> words(vector<string>{"a", "b", "c", "d", "e"});
    words.set(2, "x");
    assert(words.prod(1, 4) == "bxd");
    assert(words.max_right(1, [](string s) { return string("bxd").starts_with(s); }) == 4);
    assert(words.min_left(4, [](string s) { return string("bxd").ends_with(s); }) == 1);

    // 昇順の疎な座標でも 1 座標につき 1 ノード.
    dynamic_segtree<long long, add, zero> ordered;
    for (int i = 0; i < 10000; ++i) ordered.set(i * 10000000000LL, 1);
    assert(ordered.node_count() == 10000 && ordered.prod(1, 100000000000000LL) == 9999);
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
