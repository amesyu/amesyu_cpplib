#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/segment-tree/DynamicLazySegmentTree.hpp"
using namespace std;
using ll = long long;

mt19937 rng(43);

pair<int, int> range(int n) {
    int l = rng() % (n + 1), r = rng() % (n + 1);
    return minmax(l, r);
}

// 積が連結、作用が全文字の代入。積の順序と作用の順序がともに結果に影響する。
struct Fill {
    using S = string;
    using F = optional<char>;
    static S op(S a, S b) { return a + b; }
    static S e() { return ""; }
    static S mapping(F f, S x) { return f ? S(x.size(), *f) : x; }
    static F composition(F f, F g) { return f ? f : g; }
    static F id() { return nullopt; }
};

// 列 a と同じ操作を行い、全ての取得と探索を照合する。
template <class M, class RandomS, class RandomF, class Limit>
void check(RandomS random_s, RandomF random_f, Limit limit) {
    for (int it = 0; it < 700; ++it) {
        int n = 1 + rng() % 25;
        ll offset = array{0LL, -1000000000000000000LL, 1000000000000000000LL, -7LL}[it % 4];
        vector<typename M::S> a(n);
        for (auto& x : a) x = random_s();
        auto naive = [&](int l, int r) {
            auto s = M::e();
            for (int i = l; i < r; ++i) s = M::op(s, a[i]);
            return s;
        };
        auto same = [](const auto& x, const auto& y) {
            if constexpr (requires { x.sum; }) return x.sum == y.sum && x.len == y.len;
            else return x == y;
        };
        // 初期値は更新前の列から求める。
        dynamic_lazy_segtree<M> seg(offset, offset + n, [offset, b = a](ll l, ll r) {
            auto s = M::e();
            for (ll i = l - offset; i < r - offset; ++i) s = M::op(s, b[i]);
            return s;
        });
        for (int q = 0; q < 40; ++q) {
            auto [l, r] = range(n);
            int p = rng() % n;
            auto f = random_f();
            switch (rng() % 4) {
            case 0: seg.set(offset + p, a[p] = random_s()); break;
            case 1:
                seg.apply(offset + p, f);
                a[p] = M::mapping(f, a[p]);
                break;
            default:
                seg.apply(offset + l, offset + r, f);
                for (int i = l; i < r; ++i) a[i] = M::mapping(f, a[i]);
            }
            int count = seg.node_count();
            tie(l, r) = range(n);
            assert(same(seg.prod(offset + l, offset + r), naive(l, r)));
            assert(same(seg.all_prod(), naive(0, n)));
            assert(same(seg.get(offset + p), a[p]));
            auto g = limit();
            int right = l, left = r;
            while (right < n && g(naive(l, right + 1))) ++right;
            while (left > 0 && g(naive(left - 1, r))) --left;
            assert(seg.max_right(offset + l, g) == offset + right);
            assert(seg.min_left(offset + r, g) == offset + left);
            // 取得と探索ではノードを作らない。
            assert(seg.node_count() == count && count <= min(n, 2 * q + 3));
        }
    }
}

struct AddMin {
    using S = ll;
    using F = ll;
    static S op(S a, S b) { return min(a, b); }
    static S e() { return LLONG_MAX; }
    static S mapping(F f, S x) { return x == e() ? x : x + f; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};
bool non_negative(ll x) { return x >= 0; }

void test_boundaries() {
    // Key の両端まで使う。
    dynamic_lazy_segtree<AddMin> seg(LLONG_MIN, LLONG_MAX, [](ll, ll) { return 0LL; });
    assert(seg.all_prod() == 0 && seg.node_count() == 1);
    assert(seg.max_right<non_negative>(LLONG_MIN) == LLONG_MAX);
    assert(seg.min_left<non_negative>(LLONG_MAX) == LLONG_MIN);
    seg.apply(LLONG_MIN, LLONG_MAX, 5);
    assert(seg.node_count() == 1);
    seg.apply(-3, LLONG_MAX, -2);
    seg.apply(LLONG_MAX - 1, -10);
    seg.set(LLONG_MIN, -1);
    assert(seg.prod(LLONG_MIN + 1, -3) == 5 && seg.prod(LLONG_MIN + 1, 0) == 3);
    assert(seg.get(LLONG_MAX - 1) == -7 && seg.all_prod() == -7);
    assert(seg.max_right<non_negative>(0) == LLONG_MAX - 1);
    assert(seg.min_left<non_negative>(0) == LLONG_MIN + 1);

    // 昇順・降順・ランダムに分割しても、回転後の値が正しい。
    for (int mode = 0; mode < 3; ++mode) {
        constexpr int n = 3000;
        dynamic_lazy_segtree<AddMin> tree(-n, n, [](ll, ll) { return 0LL; });
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        if (mode == 1) reverse(order.begin(), order.end());
        if (mode == 2) shuffle(order.begin(), order.end(), rng);
        for (int i : order) tree.apply(2 * i - n, n, 1);
        assert(tree.node_count() == n);
        for (int i = 0; i < n; ++i) {
            assert(tree.get(2 * i - n) == i + 1 && tree.get(2 * i - n + 1) == i + 1);
            assert(tree.min_left(n, [&](ll x) { return x > i; }) == 2 * i - n);
        }
    }

    dynamic_lazy_segtree<AddMin, unsigned> u(UINT_MAX, [](unsigned, unsigned) { return 0LL; });
    u.apply(UINT_MAX - 1, 4);
    assert(u.get(UINT_MAX - 1) == 4 && u.get(0) == 0);

    dynamic_lazy_segtree<AddMin> empty(3, 3, [](ll, ll) { return 0LL; });
    empty.apply(3, 3, 1);
    assert(empty.all_prod() == AddMin::e() && empty.prod(3, 3) == AddMin::e());
    assert(empty.max_right<non_negative>(3) == 3 && empty.min_left<non_negative>(3) == 3);
}

int main() {
    using Affine = monoid::RangeAffineSum<>;
    check<Affine>([] { return Affine::S{ll(rng() % 5)}; },
                  [] { return Affine::F{ll(rng() % 2), ll(rng() % 4)}; },
                  [] { return [k = ll(rng() % 60)](Affine::S s) { return s.sum <= k; }; });
    check<Fill>([] { return string(rng() % 3, char('a' + rng() % 26)); },
                [] { return rng() % 5 ? Fill::F(char('A' + rng() % 26)) : nullopt; },
                [] { return [k = rng() % 20](const string& s) { return s.size() <= k; }; });
    test_boundaries();
    ll a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
