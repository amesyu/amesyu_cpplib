#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum"
#include "../../src/graph/OfflineDynamicConnectivity.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    OfflineDynamicConnectivity g(std::move(a));
    while (q--) {
        int t, u;
        std::cin >> t >> u;
        if (t <= 1) {
            int v;
            std::cin >> v;
            if (t == 0) g.link(u, v);
            else g.cut(u, v);
        } else if (t == 2) {
            long long x;
            std::cin >> x;
            g.add(u, x);
        } else {
            g.component_sum(u);
        }
    }
    for (long long x : g.run()) std::cout << x << '\n';
}
