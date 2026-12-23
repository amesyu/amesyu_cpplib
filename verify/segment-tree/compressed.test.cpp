#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/fenwick-tree/CompressedFenwickTree.hpp"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/monoid/Sum.hpp"
#include "../../src/segment-tree/CompressedLazySegmentTree.hpp"
#include "../../src/segment-tree/CompressedSegmentTree.hpp"
using namespace std;
using ll = long long;

// 連結は非可換なので、積の順序も確かめられる。
struct Concat {
    using S = string;
    static S op(S a, S b) { return a + b; }
    static S e() { return ""; }
};

mt19937 rng(41);

pair<int, int> range(int n) {
    int l = rng() % (n + 1), r = rng() % (n + 1);
    return minmax(l, r);
}

void test_point() {
    // 座標 i を offset + 3i に写す。未登録の座標と、登録範囲の外にある端点も調べる。
    for (int it = 0; it < 500; ++it) {
        int n = 1 + rng() % 12;
        ll offset = it % 2 ? -1000000000000000000LL : 1000000000000000000LL;
        auto at = [&](int i) { return offset + 3 * i; };
        compressed_segtree<Concat> seg;
        CompressedFenwickTree<> bit;
        vector<int> registered;
        for (int k = rng() % 10; k > 0; --k) {
            int p = rng() % n;
            registered.push_back(p);
            seg.add_key(at(p));
            bit.add_key(at(p));
        }
        seg.build();
        bit.build();
        int distinct = set<int>(registered.begin(), registered.end()).size();
        assert(seg.key_count() == distinct && bit.key_count() == distinct);
        vector<string> a(n);
        vector<ll> b(n);
        for (int q = 0; q < 30; ++q) {
            if (!registered.empty()) {
                int p = registered[rng() % registered.size()];
                seg.set(at(p), a[p] = string(rng() % 3, char('a' + rng() % 26)));
                ll x = int(rng() % 21) - 10;
                if (rng() % 2) bit.add(at(p), x), b[p] += x;
                else bit.set(at(p), b[p] = x);
            }
            auto [l, r] = range(n);
            // 端点は座標の間にあってもよい。
            ll shift = l < r ? -int(rng() % 3) : 0;
            string s = accumulate(a.begin() + l, a.begin() + r, string());
            assert(seg.prod(at(l) + shift, at(r) + shift) == s);
            assert(bit.sum(at(l) + shift, at(r) + shift) == accumulate(b.begin() + l, b.begin() + r, 0LL));
            assert(bit.get(at(r)) == accumulate(b.begin(), b.begin() + r, 0LL));
            assert(seg.all_prod() == accumulate(a.begin(), a.end(), string()));
            assert(bit.all_sum() == accumulate(b.begin(), b.end(), 0LL));
            int p = rng() % n;
            assert(seg.get(at(p)) == a[p] && seg.get(at(p) + 1).empty());
        }
        assert(seg.prod(LLONG_MIN, LLONG_MAX) == seg.all_prod());
        assert(bit.sum(LLONG_MIN, LLONG_MAX) == bit.all_sum());
    }

    // 整数以外のキー。同じ値を番号で区別する使い方。
    compressed_segtree<monoid::Sum<>, pair<int, int>> seg;
    for (int i : {2, 0, 1}) seg.add_key({5, i});
    seg.build();
    for (int i = 0; i < 3; ++i) seg.set({5, i}, 1 << i);
    assert(seg.prod({5, 1}, {6, 0}) == 6 && seg.get({5, 0}) == 1);
}

void test_lazy() {
    using M = monoid::RangeAffineSum<>;
    for (int it = 0; it < 1000; ++it) {
        int n = 1 + rng() % 30;
        ll offset = it % 2 ? -1000000000000000000LL : 1000000000000000000LL;
        vector<ll> a(n);
        for (ll& x : a) x = int(rng() % 11) - 5;
        struct Query { int type, l, r; };
        vector<Query> queries(rng() % 20);
        compressed_lazy_segtree<M> seg;
        int lo = n, hi = 0;
        for (auto& [type, l, r] : queries) {
            type = rng() % 5;
            if (type < 2) {
                tie(l, r) = range(n);
                seg.add_range(offset + l, offset + r);
            } else {
                l = rng() % n, r = l + 1;
                seg.add_key(offset + l);
            }
            if (l < r) lo = min(lo, l), hi = max(hi, r);
        }
        auto naive = [&](int l, int r) { return accumulate(a.begin() + l, a.begin() + r, 0LL); };
        // 登録した区間の間にできる隙間も含め、初期値を区間ごとに与える。
        seg.build([&](ll l, ll r) { return M::S{naive(l - offset, r - offset), int(r - l)}; });
        assert(seg.leaf_count() <= 2 * int(queries.size()));
        for (auto [type, l, r] : queries) {
            M::F f{int(rng() % 3) - 1, int(rng() % 7) - 3};
            if (type == 0 || type == 2) {
                if (type == 0) seg.apply(offset + l, offset + r, f);
                else seg.apply(offset + l, f);
                for (int i = l; i < r; ++i) a[i] = f.a * a[i] + f.b;
            } else if (type == 3) {
                seg.set(offset + l, {a[l] = f.b});
            } else if (type == 4) {
                assert(seg.get(offset + l).sum == a[l]);
            }
            auto s = seg.prod(offset + l, offset + r);
            assert(s.sum == naive(l, r) && s.len == r - l);
            auto all = seg.all_prod();
            assert(all.sum == (lo < hi ? naive(lo, hi) : 0) && all.len == max(0, hi - lo));
        }
    }
    compressed_lazy_segtree<M, int> edge;
    edge.add_range(INT_MAX - 2, INT_MAX);
    edge.add_key(INT_MAX - 1);
    edge.build([](int l, int r) { return M::S{0, r - l}; });
    edge.apply(INT_MAX - 2, INT_MAX, {1, 4});
    assert(edge.get(INT_MAX - 1).sum == 4 && edge.all_prod().sum == 8);
}

void test_empty() {
    compressed_segtree<monoid::Sum<>> seg;
    CompressedFenwickTree<> bit;
    compressed_lazy_segtree<monoid::RangeAddSum<>> lazy;
    lazy.add_range(3, 3);
    seg.build();
    bit.build();
    lazy.build([](ll l, ll r) { return monoid::RangeAddSum<>::S{0, int(r - l)}; });
    assert(seg.prod(-5, 5) == 0 && seg.all_prod() == 0 && seg.get(1) == 0 && seg.key_count() == 0);
    assert(bit.sum(-5, 5) == 0 && bit.all_sum() == 0 && bit.get(5) == 0);
    lazy.apply(3, 3, 7);
    assert(lazy.prod(3, 3).len == 0 && lazy.all_prod().sum == 0 && lazy.leaf_count() == 0);
}

int main() {
    test_point();
    test_lazy();
    test_empty();
    ll a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
