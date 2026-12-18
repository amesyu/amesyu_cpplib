#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/monoid/Sum.hpp"
#include "../../src/monoid/Min.hpp"
#include "../../src/monoid/Max.hpp"
#include "../../src/monoid/Gcd.hpp"
#include "../../src/monoid/Xor.hpp"
#include "../../src/monoid/RangeMinMax.hpp"
#include "../../src/monoid/RangeSum.hpp"
#include "../../src/segment-tree/SegmentTree.hpp"
#include "../../src/segment-tree/LazySegmentTree.hpp"
#include "../../src/segment-tree/PersistentLazySegmentTree.hpp"

using namespace monoid;
using ll = long long;

void test_basic() {
    std::vector<ll> a{12, 0, 30, 9};
    assert(segtree<Sum<>>(a).prod(1, 4) == 39);
    assert(segtree<Min<>>(a).prod(0, 4) == 0);
    assert(segtree<Max<>>(a).prod(1, 4) == 30);
    assert(segtree<Gcd<>>(a).prod(0, 3) == 6);
    assert(segtree<Xor<>>(a).prod(2, 4) == (30 ^ 9));
    assert(Max<double>::op(Max<double>::e(), -2.5) == -2.5);
    assert(Min<>::e() == LLONG_MAX && Max<>::e() == LLONG_MIN);
    assert(segtree<Gcd<>>(a).prod(2, 2) == 0);
    assert(segtree<Xor<>>(0).all_prod() == 0);
}

template <LazyMonoid M, class Generate, class Apply>
void check(Generate generate, Apply apply) {
    std::mt19937 rng(66);
    const int n = 19;
    std::vector<ll> a(n);
    std::vector<typename M::S> init;
    for (auto& x : a) {
        x = int(rng() % 41) - 20;
        init.push_back({x});
    }
    lazy_segtree<M> tree(init);
    persistent_lazy_segtree<M> version(init);
    for (int it = 0; it < 500; ++it) {
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) std::swap(l, r);
        if (it % 5 == 0) l = 0, r = n;
        typename M::F f = generate(int(rng() % 41) - 20, it);
        tree.apply(l, r, f);
        version = version.apply(l, r, f);
        for (int i = l; i < r; ++i) a[i] = apply(a[i], f);
        l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) std::swap(l, r);
        auto empty = M::mapping(f, M::e());
        if constexpr (requires { empty.len; })
            assert(empty.len == 0 && empty.sum == 0);
        else
            assert(empty.empty());
        for (auto x : {tree.prod(l, r), version.prod(l, r)}) {
            if constexpr (requires { x.len; }) {
                assert(x.len == r - l);
                assert(x.sum == std::accumulate(a.begin() + l, a.begin() + r, 0LL));
            } else {
                assert(x.empty() == (l == r));
                if (l < r) {
                    assert(x.min == *std::min_element(a.begin() + l, a.begin() + r));
                    assert(x.max == *std::max_element(a.begin() + l, a.begin() + r));
                }
            }
        }
    }
}

int main() {
    test_basic();
    auto value = [](ll x, int) { return x; };
    auto set = [](ll, std::optional<ll> f) { return f.value(); };
    auto add = [](ll x, ll f) { return x + f; };
    check<RangeAddSum<>>(value, add);
    check<RangeSetSum<>>(value, set);
    check<RangeAddMinMax<>>(value, add);
    check<RangeSetMinMax<>>(value, set);
    check<RangeChmin<>>(value, [](ll x, ll f) { return std::min(x, f); });
    check<RangeChmax<>>(value, [](ll x, ll f) { return std::max(x, f); });
    using C = RangeClamp<>;
    check<C>([](ll x, int i) {
        if (i % 4 == 0) return C::chmin(x);
        if (i % 4 == 1) return C::chmax(x);
        if (i % 4 == 2) return C::set(x);
        return C::F{x, x + 5};
    }, [](ll x, C::F f) { return std::clamp(x, f.min, f.max); });
    using A = RangeAffineSum<>;
    check<A>([](ll x, int i) {
        if (i % 3 == 0) return A::add(x);
        if (i % 3 == 1) return A::mul(x % 2);
        return A::set(x);
    }, [](ll x, A::F f) { return f.a * x + f.b; });

    using M = RangeSetMinMax<>;
    lazy_segtree<M> seg(std::vector<M::S>(3, {1}));
    for (ll x : {LLONG_MIN, LLONG_MAX, 0LL}) {
        seg.apply(0, 3, x);
        assert(seg.get(1).min == x && seg.all_prod().max == x);
    }
    ll a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
