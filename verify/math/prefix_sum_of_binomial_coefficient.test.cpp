#define PROBLEM "https://judge.yosupo.jp/problem/prefix_sum_of_binomial_coefficient"
#include "../../src/math/BinomPrefixSum.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int queries;
    std::cin >> queries;
    BinomPrefixSum prefix(200000);
    while (queries--) {
        int row, last;
        std::cin >> row >> last;
        std::cout << prefix.sum(row, last) << '\n';
    }
}
