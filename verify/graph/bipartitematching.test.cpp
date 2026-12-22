#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"
#include "../../src/graph/BipartiteMatching.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int left, right, count;
    std::cin >> left >> right >> count;
    BipartiteMatching graph(left, right);
    while (count--) {
        int from, to;
        std::cin >> from >> to;
        graph.add_edge(from, to);
    }
    auto pairs = graph.solve();
    std::cout << pairs.size() << '\n';
    for (auto [from, to] : pairs) std::cout << from << ' ' << to << '\n';
}
