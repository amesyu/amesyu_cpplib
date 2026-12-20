#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/graph/PRandR.hpp"

using namespace std;
using ll = long long;
constexpr ll inf = 1LL << 60;

vector<vector<ll>> floyd_warshall(const WeightedGraph<ll>& g) {
    int n = g.size();
    vector d(n, vector<ll>(n, inf));
    for (int u = 0; u < n; ++u) {
        d[u][u] = 0;
        for (auto [v, w] : g[u]) d[u][v] = min(d[u][v], w);
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (d[i][k] != inf && d[k][j] != inf)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    for (int k = 0; k < n; ++k)
        if (d[k][k] < 0)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (d[i][k] != inf && d[k][j] != inf) d[i][j] = -inf;
    return d;
}

void test() {
    assert(pruned_report_and_run(WeightedGraph<int>()).empty());
    WeightedGraph<ll> g(6);
    g.add_directed_edge(0, 1, 1);
    g.add_directed_edge(1, 2, -4);
    g.add_directed_edge(2, 1, 3);
    g.add_directed_edge(2, 3, 5);
    g.add_directed_edge(0, 3, 2);
    g.add_directed_edge(0, 4, -5);
    g.add_directed_edge(5, 5, -1);
    auto d = pruned_report_and_run(g, inf);
    assert(d == floyd_warshall(g));
    assert(d[0][0] == 0 && d[0][3] == -inf && d[0][4] == -5);
    assert(d[3][3] == 0 && d[0][5] == inf && d[5][5] == -inf);

    WeightedGraph<ll> large(3);
    large.add_directed_edge(0, 1, LLONG_MAX - 1);
    large.add_directed_edge(1, 2, 10);
    large.add_directed_edge(0, 2, LLONG_MAX - 2);
    assert(pruned_report_and_run(large)[0][2] == LLONG_MAX - 2);

    WeightedGraph<double> real(3);
    real.add_directed_edge(1, 2, -0.5);
    real.add_undirected_edge(0, 1, 0.25);
    auto r = pruned_report_and_run(real);
    assert(r[0][2] == -0.25 && r[2][0] == numeric_limits<double>::infinity());

    mt19937 rng(42);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 1 + rng() % 12, m = rng() % (n * n + 1);
        WeightedGraph<ll> graph(n);
        vector<int> p(n);
        for (int& x : p) x = rng() % 11;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            ll w = rng() % 4;
            if (trial % 3 == 1) w += p[u] - p[v]; // 負辺あり、負閉路なし
            if (trial % 3 == 2) w -= 1;           // 負閉路も許す
            graph.add_directed_edge(u, v, w);
        }
        assert(pruned_report_and_run(graph, inf) == floyd_warshall(graph));
    }
}

int main() {
    test();
    int a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
