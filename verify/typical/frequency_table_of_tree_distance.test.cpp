#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"
#include "../../src/typical/FrequencyTableOfTreeDistance.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Tree g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        g.add_undirected_edge(u, v);
    }
    auto ans = frequency_table_of_tree_distance(g);
    for (int d = 1; d < n; ++d) std::cout << ans[d] << (d + 1 == n ? '\n' : ' ');
    if (n == 1) std::cout << '\n';
}
