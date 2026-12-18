#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include <cassert>
#include "../../src/monoid/Sum.hpp"
#include "../../src/tree/StaticTopTree.hpp"
#include "../../src/tree/SubtreeProduct.hpp"
#include "../../src/tree/PathMonoidProduct.hpp"
#include "../../src/tree/PathSum.hpp"
#include "../../src/tree/FrequencyTableOfTreeDistance.hpp"
#include "../../src/tree/AuxiliaryTree.hpp"
using namespace std;

using Sum = monoid::Sum<long long>;

struct Concat {
    using S = string;
    static S op(const S& a, const S& b) { return a + b; }
    static S e() { return {}; }
};

// 各頂点で dp[v] = a[v] + Π dp[child]. 葉は a[v]+1.
struct DP {
    using Path = pair<long long, long long>;
    using Point = long long;
    static constexpr int mod = 1000000007;
    vector<long long>& a;

    Path vertex(int v) { return {1, a[v]}; }

    Path add_vertex(int v, Point x) { return {x, a[v]}; }

    Point add_edge(Path f) { return (f.first + f.second) % mod; }

    Point rake(Point a, Point b) { return a * b % mod; }

    Path compress(Path a, Path b) {
        return {a.first * b.first % mod, (a.first * b.second + a.second) % mod};
    }
};

void test() {
    assert(frequency_table_of_tree_distance(Tree(0)).empty());
    // 長い枝を複数持つ木で補正項の NTT も通す。
    Tree fork(601);
    for (int i = 1; i <= 600; ++i) fork.add_undirected_edge(i, i % 100 == 1 ? 0 : i - 1);
    auto histogram = frequency_table_of_tree_distance(fork);
    for (int d = 1; d <= 600; ++d) {
        int same = 6 * max(0, 101 - d);
        int across = 15 * max(0, min(100, d - 1) - max(1, d - 100) + 1);
        assert(histogram[d] == same + across);
    }
    mt19937 rng(42);
    for (int n : {1, 2, 11, 49, 100, 251})
        for (int type = 0; type < 4; ++type) {
            Tree g(n);
            vector<long long> a(n);
            vector<string> s(n);
            for (int i = 0; i < n; ++i) {
                a[i] = rng() % 20;
                s[i] = char('a' + a[i]);
                if (!i) continue;
                int p = i - 1;
                if (type == 1) p = 0;
                if (type == 2) p = rng() % i;
                // 長いパスの途中の異なる位置に、複数の長い枝を付ける。
                if (type == 3 && i >= 100 && i % 50 == 0) p = i / 5;
                g.add_undirected_edge(i, p);
            }
            EulerTour t(g);
            PathSum<> sums(g, a);
            SubtreeProduct<Sum> sub(g, a);
            PathMonoidProduct<Concat> path(g, s);
            StaticTopTree top(g, DP{a});
            auto aux = AuxiliaryTree(g).build({0, n - 1, n - 1});
            assert(aux.vertices.size() == size_t(n == 1 ? 1 : 2));
            if (n > 1) assert(aux.distance[1] == t.depth[n - 1]);
            vector<long long> freq(n);
            for (int i = 0; i < n; ++i) {
                vector<int> d(n, -1), q{i};
                d[i] = 0;
                for (int j = 0; j < n; ++j)
                    for (int u : g[q[j]])
                        if (d[u] < 0) {
                            d[u] = d[q[j]] + 1;
                            q.push_back(u);
                            if (u > i) ++freq[d[u]];
                        }
            }
            assert(frequency_table_of_tree_distance(g) == freq);
            for (int it = 0; it < 100; ++it) {
                int p = rng() % n;
                a[p] = rng() % 20;
                s[p] = char('a' + a[p]);
                top.update(p);
                path.set(p, s[p]);
                sums.set(p, a[p]);
                sub.set(p, a[p]);
                vector<long long> dp(n, 1), st = a;
                for (int j = n - 1; j >= 0; --j) {
                    int v = t.order[j];
                    dp[v] = (dp[v] + a[v]) % DP::mod;
                    if (j) {
                        dp[t.parent[v]] = dp[t.parent[v]] * dp[v] % DP::mod;
                        st[t.parent[v]] += st[v];
                    }
                }
                assert(top.dp.add_edge(top.all_prod()) == dp[0]);
                int u = rng() % n, v = rng() % n;
                assert(sub.prod(u) == st[u]);
                string x, y;
                long long sum = 0;
                int l = u, r = v;
                while (l != r) {
                    if (t.depth[l] >= t.depth[r]) {
                        sum += a[l];
                        x += s[l];
                        l = t.parent[l];
                    } else {
                        sum += a[r];
                        y = s[r] + y;
                        r = t.parent[r];
                    }
                }
                assert(sums.sum(u, v) == sum + a[l]);
                assert(path.prod(u, v) == x + s[l] + y && path.prod(u, v, false) == x + y);
            }
        }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
