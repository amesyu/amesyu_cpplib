#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/graph/OnlineDynamicConnectivity.hpp"
#include "../../src/graph/OfflineDynamicConnectivity.hpp"
#include "../../src/data-structure/UnionFind.hpp"

using ll = long long;

// 各更新後に辺集合から連結成分を作り直して比較する。
void test(int n, std::mt19937& rng) {
    std::vector<ll> a(n);
    for (ll& x : a) x = int(rng() % 101) - 50;
    OnlineDynamicConnectivity online(a);
    OfflineDynamicConnectivity offline(a), plain(n);
    std::vector<ll> ans, conn;
    std::vector<std::pair<int, int>> edges;
    UnionFind uf(n);
    int groups = n;
    for (int it = 0; it < 3500; ++it) {
        int u = rng() % n, v = rng() % n;
        int op = rng() % 10;
        if (op < 4 && int(edges.size()) < 3 * n) {
            if (op == 0 && !edges.empty()) std::tie(u, v) = edges[rng() % edges.size()];
            edges.emplace_back(u, v);
            bool merged = online.link(u, v);
            assert(merged == !uf.same(u, v));
            offline.link(u, v);
            plain.link(u, v);
        } else if (op < 8) {
            if (!edges.empty() && op != 7) {
                int i = rng() % edges.size();
                std::tie(v, u) = edges[i];
                edges[i] = edges.back();
                edges.pop_back();
            } else {
                auto it = std::find_if(edges.begin(), edges.end(), [&](auto e) {
                    return std::minmax(e.first, e.second) == std::minmax(u, v);
                });
                if (it != edges.end()) edges.erase(it);
            }
            bool split = online.cut(u, v);
            assert(split == (online.components() > groups));
            offline.cut(u, v);
            plain.cut(u, v);
        } else {
            ll delta = int(rng() % 201) - 100;
            online.add(u, delta);
            offline.add(u, delta);
            a[u] += delta;
        }
        uf = UnionFind(n);
        groups = n;
        for (auto [x, y] : edges) groups -= uf.unite(x, y);
        assert(online.components() == groups);
        if (it % 4) continue;
        u = rng() % n;
        v = rng() % n;
        ll sum = 0;
        for (int x = 0; x < n; ++x) if (uf.same(u, x)) sum += a[x];
        assert(online.same(u, v) == uf.same(u, v));
        assert(online.component_sum(u) == sum && online.size(u) == uf.size(u));
        auto record = [&](int id, ll answer) {
            assert(id == int(ans.size()));
            ans.push_back(answer);
        };
        record(offline.same(u, v), uf.same(u, v));
        record(offline.component_sum(u), sum);
        record(offline.size(u), uf.size(u));
        record(offline.components(), groups);
        plain.same(u, v);
        conn.push_back(uf.same(u, v));
        if (it == 500) assert(offline.run() == ans);
    }
    assert(offline.run() == ans && plain.run() == conn);
}

// 4 頂点の閉路を橋でつなぎ、二分を繰り返して複数レベルで代替辺を使う。
void split_cycles() {
    constexpr int n = 1024;
    OnlineDynamicConnectivity online(n);
    OfflineDynamicConnectivity offline(n);
    std::vector<ll> ans;
    auto link = [&](int u, int v) {
        online.link(u, v);
        offline.link(u, v);
    };
    auto cut = [&](int u, int v, bool split) {
        bool actual = online.cut(v, u);
        assert(actual == split);
        offline.cut(u, v);
    };
    auto check = [&](int u, int size, ll sum) {
        assert(online.size(u) == size && online.component_sum(u) == sum);
        offline.size(u);
        offline.component_sum(u);
        ans.push_back(size);
        ans.push_back(sum);
    };
    for (int i = 0; i < n; ++i) {
        online.add(i, i);
        offline.add(i, i);
        if (i) link(i - 1, i);
    }
    assert(online.same(n - 1, 0) && online.same(0, n - 1));
    for (int i = 0; i < n; i += 4) link(i, i + 3);
    for (int len = n / 2; len >= 4; len /= 2) {
        for (int i = 0; i < n; i += len * 2) {
            cut(i + len - 1, i + len, true);
            check(i, len, (2 * i + len - 1) * len / 2);
        }
    }
    for (int i = 0; i < n; i += 4) {
        cut(i + 1, i + 2, false);
        check(i, 4, 4 * i + 6);
        cut(i, i + 3, true);
        check(i + 2, 2, 2 * i + 5);
    }
    for (int i = 2; i < n; i += 2) link(i - 1, i);
    check(0, n, n * (n - 1) / 2);
    assert(online.components() == 1 && offline.run() == ans);
}

int main() {
    OnlineDynamicConnectivity online(0);
    OfflineDynamicConnectivity offline(0);
    assert(online.components() == 0 && offline.run().empty());
    offline.components();
    assert(offline.run() == std::vector<ll>{0});
    split_cycles();
    std::mt19937 rng(521);
    for (int n : {1, 2, 3, 7, 16, 31, 64, 129}) test(n, rng);
    ll a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
