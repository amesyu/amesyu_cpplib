#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/WeightedUnionFind.hpp"
using namespace std;
using Perm = array<int, 3>;

Perm compose(Perm a, Perm b) {
    return {a[b[0]], a[b[1]], a[b[2]]};
}

Perm unit() {
    return {0, 1, 2};
}

Perm inverse(Perm a) {
    Perm b;
    for (int i = 0; i < 3; ++i) b[a[i]] = i;
    return b;
}

void test() {
    WeightedUnionFind<> uf(5);
    assert(uf.unite(1, 2, 5));
    assert(uf.unite(0, 1, -2));
    assert(uf.diff(0, 2) == 3 && uf.diff(2, 0) == -3);
    assert(!uf.unite(0, 2, 3));
    assert(uf.merge(2, 0, -3) == uf.find(0));
    assert(uf.merge(0, 2, 4) == -1 && uf.diff(0, 2) == 3);
    assert(uf.size(0) == 3 && uf.groups().size() == 3 && !uf.same(0, 3));
    assert(uf.merge(4, 4, 1) == -1);

    // 非可換群でも経路圧縮・根の交換後に積の順序が保たれることを確認.
    constexpr int n = 80;
    WeightedUnionFind<Perm, compose, unit, inverse> p(n);
    mt19937 rng(51);
    vector<Perm> a(n, unit());
    vector<int> component(n);
    iota(component.begin(), component.end(), 0);
    for (auto& x : a) shuffle(x.begin(), x.end(), rng);
    for (int it = 0; it < 1000; ++it) {
        int x = rng() % n, y = rng() % n;
        bool same = component[x] == component[y];
        assert(p.same(x, y) == same);
        Perm w = compose(inverse(a[x]), a[y]);
        if (same) {
            assert(p.diff(x, y) == w);
            swap(w[0], w[1]);
            assert(p.merge(x, y, w) == -1);
        } else {
            assert(p.merge(x, y, w) >= 0);
            int old = component[y];
            for (int& c : component)
                if (c == old) c = component[x];
        }
        assert(p.size(x) == count(component.begin(), component.end(), component[x]));
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
