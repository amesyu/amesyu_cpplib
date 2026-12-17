#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/flow/Dinic.hpp"
#include "../../src/flow/MinCostFlow.hpp"
#include "../../src/flow/FordFulkerson.hpp"
using namespace std;

void test() {
    mt19937 rng(19);
    for (int it = 0; it < 120; ++it) {
        int n = 2 + rng() % 7;
        mf_graph<int> a(n);
        FordFulkerson<int> b(n);
        for (int i = 0; i < 30; ++i) {
            int s = rng() % n, t = rng() % n, c = rng() % 9;
            a.add_edge(s, t, c);
            b.add_edge(s, t, c);
        }
        int f = a.flow(0, n - 1);
        assert(f == b.flow(0, n - 1));
        auto cut = a.min_cut(0);
        for (auto e : a.edges())
            if (cut[e.from] && !cut[e.to]) f -= e.cap;
        assert(f == 0);
    }
    mcf_graph<int, long long> g(4);
    g.add_edge(0, 1, 2, 1);
    g.add_edge(1, 3, 2, 1);
    g.add_edge(0, 2, 1, 3);
    g.add_edge(2, 3, 1, 1);
    assert((g.slope(0, 3) == vector<pair<int, long long>>{{0, 0}, {2, 4}, {3, 8}}));
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
