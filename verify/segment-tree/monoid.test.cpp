#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/monoid/Monoid.hpp"
#include "../../src/monoid/MinCount.hpp"
#include "../../src/segment-tree/SegmentTree.hpp"
#include "../../src/segment-tree/LazySegmentTree.hpp"
#include "../../src/segment-tree/PersistentLazySegmentTree.hpp"

struct Sum {
    using S = long long;
    static S op(const S& a, const S& b) { return a + b; }
    static S e() { return 0; }
};

struct WrongOp : Sum {
    static int op(S, S);
};

struct MissingIdentity {
    using S = int;
    static S op(S, S);
};

struct WrongMapping : MinCount<> {
    static int mapping(F, S);
};

struct WrongComposition : MinCount<> {
    static S composition(F, F);
};

struct WrongId : MinCount<> {
    static void id();
};

static_assert(monoid::Monoid<Sum> && !monoid::LazyMonoid<Sum>);
static_assert(monoid::LazyMonoid<MinCount<>>);
static_assert(!monoid::Monoid<int>);
static_assert(!monoid::Monoid<WrongOp>);
static_assert(!monoid::Monoid<MissingIdentity>);
static_assert(!monoid::LazyMonoid<WrongMapping>);
static_assert(!monoid::LazyMonoid<WrongComposition>);
static_assert(!monoid::LazyMonoid<WrongId>);

// 一次関数の合成は順序で結果が変わる。
struct AffineSum {
    struct S { long long sum, len; };
    struct F { long long a, b; };
    static S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {f.a * x.sum + f.b * x.len, x.len}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static F id() { return {1, 0}; }
};

int main() {
    std::vector<AffineSum::S> a{{1, 1}, {2, 1}, {3, 1}, {4, 1}};
    segtree<AffineSum> plain(a);
    lazy_segtree<AffineSum> lazy(a);
    persistent_lazy_segtree<AffineSum> original(a);
    auto version = original;
    for (auto f : {AffineSum::F{2, 1}, AffineSum::F{3, -1}}) {
        lazy.apply(0, 4, f);
        version = version.apply(0, 4, f);
    }
    assert(plain.prod(1, 3).sum == 5 && original.prod(1, 3).sum == 5);
    assert(lazy.prod(1, 3).sum == 34 && version.prod(1, 3).sum == 34);
    long long x, y;
    std::cin >> x >> y;
    std::cout << x + y << '\n';
}
